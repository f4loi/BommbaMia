#pragma once
#include <array>
#include <cstdint>
#include <stdexcept>
#include <cassert>

template <typename DataType, std::size_t Capacity>
struct Slotmap
{
    using value_type = DataType;
    using index_type = std::uint32_t;
    using gen_type = index_type;
    using key_type = struct
    {
        index_type id;
        index_type gen;
    };
    using iterator = value_type *;
    using const_iterator = value_type const *;

    constexpr explicit Slotmap() : size_(0), freelist_(0), generation_(0)
    {
        clear();
    }

    [[nodiscard]] constexpr std::size_t size() const noexcept { return size_; }
    [[nodiscard]] constexpr std::size_t capacity() const noexcept { return Capacity; }
    [[nodiscard]] constexpr key_type push_back(value_type &&newVal)
    {
        auto reserveid = allocate();
        if (reserveid == -1)
        {
            return {}; // Retorna una clave especial si no se pudo reservar espacio
        }

        auto &slot = indices_[reserveid];
        // Mueve los datos
        data_[slot.id] = newVal;
        erase_[slot.id] = reserveid;
        auto key{slot};
        key.id = reserveid;

        return key; // Devuelve la clave válida
    }
    [[nodiscard]] constexpr key_type push_back(value_type const &newVal)
    {
        return push_back(value_type{newVal});
    }
    constexpr void clear() noexcept
    {
        freelist_init();
    }
    constexpr bool erase(key_type key) noexcept
    {
        if (!is_valid(key))
            return false;
        free(key);

        return true;
    }
    [[nodiscard]] constexpr bool is_valid(key_type key) const noexcept
    {
        if (key.id >= Capacity || indices_[key.id].gen != key.gen)
            return false;
        return true;
    }

    [[nodiscard]] constexpr iterator begin() noexcept { return data_.begin(); }
    [[nodiscard]] constexpr iterator end() noexcept { return data_.begin() + size_; }

    [[nodiscard]] constexpr iterator cbegin() const noexcept { return data_.cbegin(); }
    [[nodiscard]] constexpr iterator cend() const noexcept { return data_.cbegin() + size_; }

public:
    // Método público para acceder a los datos de forma segura
    constexpr value_type &get(key_type key)
    {
        assert(is_valid(key)); // Asegúrate de que la clave es válida
        return data_[key.id];  // Devuelve el valor asociado a la clave
    }

private:
    [[nodiscard]] constexpr index_type allocate() noexcept
    {
        if (freelist_ >= Capacity)
        {
            return -1; // Retorna un valor especial para indicar error
        }
        assert(freelist_ < Capacity);

        // Reserva el slot
        auto slotid = freelist_;
        freelist_ = indices_[slotid].id;
        // Inicializa el slot
        auto &slot = indices_[slotid];
        slot.id = size_; // Asigna el índice del tamaño actual
        slot.gen = generation_;

        ++size_; // Incrementamos el tamaño después de reservar un slot
        ++generation_;

        return slotid;
    }

    constexpr void free(key_type key) noexcept
    {
        assert(is_valid(key));

        auto &slot = indices_[key.id];
        auto dataid = slot.id;

        if (dataid >= size_)
        {
            return; // Verifica que el índice sea válido
        }

        slot.id = freelist_;
        slot.gen = generation_;
        freelist_ = key.id;

        if (dataid != size_ - 1)
        {
            data_[dataid] = data_[size_ - 1];
            erase_[dataid] = erase_[size_ - 1];
            indices_[erase_[dataid]].id = dataid;
        }
        --size_;
        ++generation_;
    }

    constexpr void freelist_init() noexcept
    {
        for (index_type i{}; i < indices_.size(); i++)
        {
            indices_[i].id = i + 1;
        }
        freelist_ = 0;
    }

    index_type size_{};
    index_type freelist_{};
    gen_type generation_{};
    std::array<value_type, Capacity> data_{};
    std::array<key_type, Capacity> indices_{};
    std::array<index_type, Capacity> erase_{};
};