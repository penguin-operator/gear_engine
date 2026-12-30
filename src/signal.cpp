#include <functional>
#include <vector>

using std::vector;
using std::function;

namespace gear {
	template<typename... Args> struct signal : vector<function<void(Args...)>> {
	public:
		signal() : vector<function<void(Args...)>>{} {}

		void remove(function<void(Args...)> func)  {
			auto position = this->end();
			if ((position = find(this->begin(), this->end(), func)) != this->end())
				this->erase(position);
		}
		void operator()(Args... args) {
			for (const auto& callback : *this)
				callback(args...);
		}
	};
}
