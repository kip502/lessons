#include <string_view>
#include <iterator>
#include <iostream>

class split_iterator {
public:
    using value_type = std::string_view;
    using difference_type = std::ptrdiff_t;
    using reference = std::string_view;
    using pointer = void;
    using iterator_category = std::forward_iterator_tag;

    constexpr split_iterator() noexcept : src_(), delim_(0), pos_(npos_), next_(npos_) {}
    constexpr split_iterator(std::string_view src, char delim) noexcept
        : src_(src), delim_(delim), pos_(0)
    {
        find_next();
    }

    // Разыменование безопасно: если итератор == end(), бросаем logic_error
    reference operator*() const {
        if (pos_ == npos_)
            throw std::logic_error("dereference of end iterator");
        return src_.substr(pos_, token_length());
    }

    constexpr split_iterator& operator++() noexcept {
        if (pos_ == npos_) return *this;
        if (next_ == npos_) {
            pos_ = npos_;
            next_ = npos_;
        } else {
            pos_ = next_ + 1;
            find_next();
        }
        return *this;
    }

    constexpr split_iterator operator++(int) noexcept {
        split_iterator tmp(*this);
        ++(*this);
        return tmp;
    }

    friend constexpr bool operator==(const split_iterator& a, const split_iterator& b) noexcept {
        // Две реализации считаются равными, если обе в end, либо если все поля совпадают
        if (a.pos_ == npos_ && b.pos_ == npos_) return true;
        return a.src_.data() == b.src_.data() && a.src_.size() == b.src_.size()
            && a.delim_ == b.delim_ && a.pos_ == b.pos_ && a.next_ == b.next_;
    }

    friend constexpr bool operator!=(const split_iterator& a, const split_iterator& b) noexcept {
        return !(a == b);
    }

private:
    static constexpr std::size_t npos_ = std::string_view::npos;
    std::string_view src_;
    char delim_;
    std::size_t pos_;
    std::size_t next_;

    constexpr std::size_t token_length() const noexcept {
        return next_ == npos_ ? (src_.size() - pos_) : (next_ - pos_);
    }

    constexpr void find_next() noexcept {
        if (pos_ == npos_ || pos_ > src_.size()) {
            pos_ = npos_;
            next_ = npos_;
            return;
        }
        next_ = src_.find(delim_, pos_);
        // Если next_ == npos_, operator* вернёт остаток строки; не изменяем pos_ здесь.
    }
};

class split_range {
public:
    explicit split_range(std::string_view s, char d) noexcept : src_(s), delim_(d) {}
    constexpr split_iterator begin() const noexcept { return split_iterator{src_, delim_}; }
    constexpr split_iterator end() const noexcept { return split_iterator{}; }
private:
    std::string_view src_;
    char delim_;
};

void print_split(std::string_view str, char delim) {
    for (auto it = split_range(str, delim).begin(), e = split_range(str, delim).end(); it != e; ++it) {
        std::cout << '[' << *it << ']';
    }
    std::cout << '\n';
}

int main() {
    std::string_view test_string{"a,b,c,d"};
    print_split(test_string, ','); // [a][b][c][d]

    std::string_view test2{",x,,y,"};
    print_split(test2, ','); // [][][x][][y][]
    return 0;
}