export module stack;

import std;

export namespace ds {
    template<typename Element>
    class stack {
    private:
        std::vector<Element> container;
    public:
        stack() = default;

        explicit stack(std::size_t capacity) {
            container.reserve(capacity);
        }

        Element pop() {
            Element e = std::move(container.back());
            container.pop_back();
            return e;
        }

        const Element& top() const {
            return container.back();
        }

        void push(const Element& e) {
            container.push_back(e);
        }

        std::size_t size() const {
            return container.size();
        }

        bool empty() const {
            return container.empty();
        }
    };
}