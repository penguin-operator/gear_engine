#pragma once

#include <vector>

using std::vector;

namespace gear {
	struct node {
	private:
		static vector<node> entities;
		vector<node*> children;
		node* parent;
		bool had_parents = false;
	public:
		const char* name;
		node(const char* name);
		~node();
		node* get_parent() const;
		vector<node*> get_children() const;
		node& add_child(node& child);
		bool reparent(node& new_parent);
		bool can_reparent(node& new_parent);
		virtual void init();
		virtual void loop(double delta);
		virtual void fixed_loop(double delta);
		bool operator==(node other);
	};
}
