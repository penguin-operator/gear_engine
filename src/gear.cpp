#include "node.cpp"
#include "signal.cpp"
#include "resource.cpp"
#include "gpu.cpp"
#include <print>

using gear::node;
using gear::resource;
using gear::signal;
using std::println;

struct texture {
public:
	struct color {
	public:
		unsigned char r, g, b, a;
		color(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 0xff) : r(r), g(g), b(b), a(a) {}
		color(int c) : a(~(c>>24&0xff)), r(c>>16&0xff), g(c>>8&0xff), b(c&0xff) {}
	};
	int width, height;
	color *pixels;
};

struct player : node {
public:
	using node::node;

	void init() override {
		println("${}.enter();", name);
	}

	void exit() override {
		println("${}.exit();", name);
	}
};

int main() {
	resource sprite = new texture { 8, 8, new texture::color[] {
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
		0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
	}};
	signal<> node_update;
	node_update.push_back([]() {
		std::println("hello world");
	});
	node_update();
	node root = node("", {
		new player("player"),
		new node("enemy0"),
		new node("enemy1"),
		new node("enemy2"),
	});
}
