#include<iostream>
#include<vector>
#include<unordered_map>
#include<queue>
#include<string>

using namespace std;

struct File {
	bool type;//0:file   1:catalog
	string name;
	long long size = 0, LD = 0, LR = 0, kid = 0, des = 0;
	unordered_map<string, File*> forward;
	File(bool tp, string name) :type(tp), name(name) {}
	File(bool tp, string name, long long size) :type(tp), name(name), size(size) {}
};
File* root = new File(1, "root");

vector<string> parsePath(const string& path) {
	vector<string> fname;
	size_t pos = 0;

	while (pos < path.size()) {
		if (path[pos] == '/') {
			pos++;
			continue;
		}
		size_t end = path.find('/', pos);
		if (end == string::npos) end = path.size();
		fname.push_back(path.substr(pos, end - pos));
		pos = end;
	}
	return fname;
}

bool path_check(const string& path) {//path check
	bool path_error = 0;
	bool repeat = 0;//double'/'?
	int idx = 0;
	
	if (path[idx] == '/') {
		while (path[idx]) {
			char c = path[idx++];
			if (!((46 < c && c < 58) || (64 < c && c < 91) || (96 < c && c < 123))) {//word check
				path_error = 1;
				break;
			}
			if (!repeat) {
				if (c == '/')
					repeat = 1;//mark
			}
			else {//last time'/'
				if (c == '/') {
					path_error = 1;
					break;
				}
				else
					repeat = 0;
			}
		}
	}
	else
		path_error = 1;
	return path_error;
}

bool create(const string& path, const long long& size) {
	if (size <= 0)
		return 0;
	vector<string> fname = parsePath(path);
	vector<File*> fnode;
	File* cur = root;

	for (int i = 0; i < fname.size(); i++) {
		bool is_last = (i == fname.size() - 1);//end of the path?
		const string& name = fname[i];

		auto it = cur->forward.find(name);
		if (it != cur->forward.end()) {//match
			File* child = it->second;
			if (is_last) {//end of path
				if (child->type)//catalog,replace failed
					return 0;
				else {//file,replace
					long long tmp = child->size;
					if ((cur->LD && cur->kid + size - tmp > cur->LD) || (cur->LR && cur->des + size - tmp > cur->LR))//kid overflow? descendants overflow?
						return 0;
					for (File* f : fnode)
						if (f->LR && f->des + size - tmp > f->LR)//descendants overflow?
							return 0;

					for (File* f : fnode)
						f->des += size - tmp;
					cur->des += size - tmp;
					cur->kid += size - tmp;
					child->size = size;
					return 1;
				}
			}
			else {
				if (child->type) {//catalog
					fnode.push_back(cur);
					cur = child;
				}
				else
					return 0;//file,create failed,not found
			}
		}
		else {
			if (is_last) {
				if ((cur->LD && cur->kid + size > cur->LD) || (cur->LR && cur->des + size > cur->LR))//children overflow? descendants overflow?
					return 0;
				for (File* f : fnode)
					if (f->LR && f->des + size > f->LR)//descendants overflow?
						return 0;

				for (File* f : fnode)
					f->des += size;
				cur->des += size;
				cur->kid += size;
				File* newf = new File(0, name, size);
				cur->forward[name] = newf;
				return 1;
			}
			else {
				if (cur->LR && cur->des + size > cur->LR)//descandants overflow?target surly not exist
					return 0;
				File* newf = new File(1, name);
				cur->forward[name] = newf;
				fnode.push_back(cur);
				cur = newf;
			}
		}
	}
	return 0;
}

void destroy(File* cur) {
	if (!cur) return;
	vector<File*> children;

	for (auto& it : cur->forward)
		children.push_back(it.second);
	for (File* child : children)
		destroy(child);

	delete cur;
}

bool remove(const string& path) {
	vector<string> fname = parsePath(path);
	vector<File*> fnode;
	File* cur = root;

	for (int i = 0; i < fname.size(); i++) {
		bool is_last = (i == fname.size() - 1);//end of the path?
		const string& name = fname[i];

		auto it = cur->forward.find(name);
		if (it != cur->forward.end()) {//match
			File* child = it->second;
			if (is_last) {//end of path
				long long kid = 0, des = 0;
				if (child->type)//catalog
					des = child->des;
				else//file
					kid = child->size;
				destroy(child);
				cur->forward.erase(name);
				for (File* f : fnode)
					f->des -= kid + des;
				cur->des -= kid + des;
				cur->kid -= kid;
				return 1;
			}
			else {
				if (child->type) {//catalog
					fnode.push_back(cur);
					cur = child;
				}
				else
					return 0;//not catalog,not found
			}
		}
		else//no match,not found
			return 0;
	}
	return 0;
}

bool quota(const string& path, const long long& ld, const long long& lr) {
	if (ld < 0 || lr < 0)
		return 0;
	vector<string> fname = parsePath(path);
	vector<File*> fnode;
	File* cur = root;

	for (int i = 0; i < fname.size(); i++) {
		bool is_last = (i == fname.size() - 1);//end of the path?
		const string& name = fname[i];

		auto it = cur->forward.find(name);
		if (it != cur->forward.end()) {//match
			File* child = it->second;
			if (is_last) {//end of path
				if (child->type) {//catalog
					if ((ld && child->kid > ld) || (lr && child->des > lr))//fixed?
						return 0;

					child->LD = ld;
					child->LR = lr;
					return 1;
				}
				else//file,quota failed
					return 0;
			}
			else {
				if (child->type)//catalog
					cur = child;
				else
					return 0;//file,not found
			}
		}
		else//no match
			return 0;
	}
	if ((ld && cur->kid > ld) || (lr && cur->des > lr))
		return 0;

	root->LD = ld;
	root->LR = lr;
	return 1;
}

void display(File* root) {
	if (!root) return;

	queue<File*> q;
	q.push(root);

	while (!q.empty()) {
		size_t level_size = q.size();
		for (size_t i = 0; i < level_size; i++) {
			File* cur = q.front();
			q.pop();
			cout << "///" << cur->name << " des:" << cur->des << "(" << cur->LR << ") " << " kid:" << cur->kid << "(" << cur->LD << ") " << "/// ";

			for (auto it : cur->forward) {
				File* child = it.second;
				q.push(child);
			}
		}
		cout << "\n";
	}
}

int main() {
	vector<char> res;
	int n;
	cin >> n;
	while (n--) {
		char op;
		string path;
		cin >> op;
		cin.ignore();
		cin >> path;

		if (path_check(path)) {
			res.push_back('N');
			continue;
		}

		switch (op) {
		case 'C':
			long long size;
			cin >> size;
			if (create(path, size))
				res.push_back('Y');
			else
				res.push_back('N');
			break;
		case 'R':
			remove(path);
			res.push_back('Y');
			break;
		case 'Q':
			long long ld, lr;
			cin >> ld >> lr;
			if (quota(path, ld, lr))
				res.push_back('Y');
			else
				res.push_back('N');
			break;
		}
		//display(root);
		//cout << "\n";
	}
	for (auto it : res)
		cout << it << "\n";

	return 0;
}