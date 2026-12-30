#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

namespace gear {
	template<typename R> struct resource {
	private:
		int* referers;
		R* data;
	public:
		const char* path;

		resource(R* r = nullptr, const char* path = nullptr)  : referers(new int(r ? 1 : 0)), data(r), path(path) {}

		resource(resource<R>& r)  : referers(r.referers), data(r.data), path(r.path) {
			++*referers;
		}

		~resource() {
			if (--*referers == 0) {
				delete data;
				delete referers;
			}
		}

		static resource<R> load(const char* path) {
			struct stat st;
			stat(path, &st);
			char* buf = new char[st.st_size];
			int file = open(path, O_RDONLY);
			read(file, buf, st.st_size);
			return resource(new R(buf), path);
		}
	};
}
