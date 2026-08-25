#pragma once
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace cad {

template <class T>
class ControlGrid {
public:
    ControlGrid() = default;

    ControlGrid(std::size_t nu, std::size_t nv)
        : nu_(nu), nv_(nv), data_(nu * nv) {}

    ControlGrid(std::size_t nu, std::size_t nv, const T& init)
        : nu_(nu), nv_(nv), data_(nu * nv, init) {}

    [[nodiscard]] std::size_t u_count() const noexcept { return nu_; }
    [[nodiscard]] std::size_t v_count() const noexcept { return nv_; }
    [[nodiscard]] bool empty() const noexcept { return data_.empty(); }

    T& operator()(std::size_t u, std::size_t v) {
        return data_.at(index(u, v));
    }

    const T& operator()(std::size_t u, std::size_t v) const {
        return data_.at(index(u, v));
    }

    [[nodiscard]] const std::vector<T>& data() const noexcept { return data_; }
    [[nodiscard]] std::vector<T>& data() noexcept { return data_; }

private:
    [[nodiscard]] std::size_t index(std::size_t u, std::size_t v) const {
        if (u >= nu_ || v >= nv_) {
            throw std::out_of_range("ControlGrid index out of range");
        }
        return u * nv_ + v;
    }

    std::size_t nu_ = 0;
    std::size_t nv_ = 0;
    std::vector<T> data_;
};

} // namespace cad
