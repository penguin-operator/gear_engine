#include <cstring>
#include <algorithm>
#include <vector>

using std::find;
using std::memcmp;
using std::vector;

namespace gear {
	struct node {
	private:
		vector<node*> children = {};
		node* parent = nullptr;
		bool had_parents = false;
		bool paused = false;

		static void collect_childs(vector<node*>& childs, node& parent) {
			for (auto child : parent.get_children()) {
				childs.push_back(child);
				collect_childs(childs, *child);
			}
		}

		void unparent() {
			if (parent) {
				auto self = find(parent->children.begin(), parent->children.end(), this);
				if (self != parent->children.end())
					parent->children.erase(self);
			}
		}
	protected:
		virtual void init() {}
		virtual void loop(double delta) {}
		virtual void step(double delta) {}
		virtual void exit() {}
	public:
		const char* name;
		short fps = 60;

		node(const char* name, vector<node*> children = {}) : name(name) {
			if (!had_parents) {
				init();
				had_parents = true;
			}
			for (const auto child : children)
				add_child(child);
		}

		~node() {
			exit();
			for (const auto child : children) {
				child->parent = nullptr;
				delete child;
			}
			unparent();
		}

		node* get_parent() const {
			return parent;
		}

		vector<node*> get_children() const {
			return children;
		}

		void add_child(node* child) {
			children.push_back(child);
			child->parent = this;
		}

		bool reparent(const node& new_parent) {
			if (!parent || parent == &new_parent || this == &new_parent)
				return false;
			vector<node*> childs;
			collect_childs(childs, *this);
			return find(childs.begin(), childs.end(), &new_parent) == childs.end();
		}

		bool can_reparent(const node& new_parent) {
			if (!can_reparent(new_parent))
				return false;
			if (parent)
				parent->children.erase(find(parent->children.begin(), parent->children.end(), this));
			parent = &(node&)new_parent;
			parent->children.push_back(this);
			return true;
		}

		bool operator==(const node& other) const {
			if (this == &other)
				return true;
			if (dynamic_cast<const node*>(this) == dynamic_cast<const node*>(&other))
				return !memcmp((void*)this, (void*)&other, sizeof(node));
			else
				return false;
		}
	};
}
