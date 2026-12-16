#include <signal>

using gear::signal;

template<typename... Args>
void signal<Args...>::remove(function<void(Args...)> func) {
	auto position = this->end();
	if ((position = find(this->begin(), this->end(), func)) != this->end())
		this->erase(position);
}

template<typename... Args>
void signal<Args...>::operator()(Args... args) {
	for (auto& callback : this)
		callback(args...);
}
