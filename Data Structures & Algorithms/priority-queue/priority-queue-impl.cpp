#include <vector>
namespace my {
class priority_queue {
   public:
    void heapify(const std::vector<int>& nums) {
        m_heap.clear();
        for (auto num : nums) {
            m_heap.push_back(num);
        }

        size_t n = getSize();
        if (n <= 1) return;
        size_t last_childful_node = n - 1;
        size_t i = get_parent_id(last_childful_node);
        while (i > 0) {
            siftDown(i);
            i--;
        }
        siftDown(0);
    }

    void push(int ele) {
        m_heap.push_back(ele);
        siftUp(getSize() - 1);
    }

    int pop() {
        if (isEmpty()) {
            return -1;
        }
        int top = m_heap.front();
        m_heap.front() = std::move(m_heap.back());
        m_heap.pop_back();
        if (!isEmpty()) {
            siftDown(0);
        }

        return top;
    }

    int top() { return getSize() ? m_heap.front() : -1; }

    bool isEmpty() { return getSize() == 0ULL; }
    size_t getSize() { return m_heap.size(); }

   private:
    size_t get_parent_id(size_t i) { return (i - 1) / 2; }
    std::pair<size_t, size_t> get_children_id(size_t i) { return {(2 * i + 1), (2 * i + 2)}; }

    void siftUp(size_t i) {
        if (i == 0ULL) return;
        size_t id = i;

        while (id) {
            size_t parent_id = get_parent_id(id);
            int& ele = m_heap[id];
            int& ele_parent = m_heap[parent_id];
            if (ele < ele_parent) {
                std::swap(ele, ele_parent);
                id = parent_id;
            } else
                break;
        }
    }

    void siftDown(size_t i) {
        size_t id = i;
        size_t sz = getSize();
        if (sz <= 1) return;
        size_t lvl = std::floor(log2(sz));
        size_t k = pow(2, lvl) - 1;

        while (id < k) {
            std::pair child_id = get_children_id(id);
            size_t child = child_id.first;
            if (child >= sz) break;
            if (child_id.second < sz && m_heap[child_id.second] < m_heap[child])
                child = child_id.second;
            if (m_heap[child] < m_heap[id]) {
                std::swap(m_heap[id], m_heap[child]);
                id = child;
            } else {
                break;
            };
        }
    }

   private:
    std::vector<int> m_heap;
};

}  // namespace my