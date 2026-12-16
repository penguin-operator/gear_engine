#include <node>

#include <cstring>
#include <algorithm>
#include <vector>

using std::find;
using std::memcmp;
using gear::node;

static void collect_childs(vector<node*>& childs, node& parent) {
	for (auto child : parent.get_children()) {
		childs.push_back(child);
		collect_childs(childs, *child);
	}
}

node::node(const char* name) : name(name) {
	had_parents = false;
}

node::~node() {
	if (parent)
		parent->children.erase(find(parent->children.begin(), parent->children.end(), this));
}

node* node::get_parent() const {
	return parent;
}

vector<node*> node::get_children() const {
	return children;
}

node& node::add_child(node& child) {
	children.push_back(&child);
	child.parent = this;
	if (!child.had_parents) {
		child.init();
		child.had_parents = true;
	}
	return *this;
}

bool node::can_reparent(node& new_parent) {
	if (!parent || parent == &new_parent || this == &new_parent)
		return false;
	vector<node*> childs;
	collect_childs(childs, *this);
	return find(childs.begin(), childs.end(), &new_parent) == childs.end();
}

bool node::reparent(node& new_parent) {
	if (!can_reparent(new_parent))
		return false;
	if (parent)
		parent->children.erase(find(parent->children.begin(), parent->children.end(), this));
	parent = &new_parent;
	parent->children.push_back(this);
	return true;
}

bool node::operator==(node& other) {
	if (this == &other)
		return true;
	if (dynamic_cast<const node*>(this) == dynamic_cast<const node*>(&other))
		return !memcmp(this, &other, sizeof(node));
	else
		return false;
}
