#include <node.h>

#include <algorithm>
#include <vector>

using std::find;
using gear::node;

static void collect_childs(vector<node*>& childs, node& parent) {
	for (auto child : parent.get_children()) {
		childs.push_back(child);
		collect_childs(childs, *child);
	}
}

node::node(const char* name) : name(name) {
	entities.push_back(*this);
}

node::~node() {
	if (parent) parent->children.erase(find(parent->children.begin(), parent->children.end(), this));
	entities.erase(find(entities.begin(), entities.end(), *this));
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
		child.had_parents = true;
		child.init();
	}
	return *this;
}

bool node::can_reparent(node& new_parent) {
	if (parent == &new_parent) return false;
	vector<node*> childs;
	collect_childs(childs, *this);
	return find(childs.begin(), childs.end(), &new_parent) == childs.end();
}

bool node::reparent(node& new_parent) {
	if (!can_reparent(new_parent)) return false;
	parent->children.erase(find(parent->children.begin(), parent->children.end(), this));
	parent = &new_parent;
	parent->children.push_back(this);
	return true;
}

bool node::operator==(node other) {
	return *this == other;
}
