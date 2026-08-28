//
// Created by KaeruClient on 2026/08/28.
//

#pragma once
#include <cstddef>
#include <cstdint>
#include <span>

namespace kcm {
    class address {
        using uintptr = std::uintptr_t;
    public:
        constexpr address() noexcept : m_address(0) {}
        constexpr address(const uintptr address) noexcept : m_address(address) {}
        address(const void* address) noexcept : m_address(reinterpret_cast<uintptr>(address)) {}

        template <typename T>
        [[nodiscard]] constexpr auto as() const noexcept -> T {
            return reinterpret_cast<T>(m_address);
        }

        [[nodiscard]] auto rip(const std::int32_t offset, const std::int32_t instructionLength) const noexcept -> address {
            if (!m_address) return invalid_address();
            const auto relativeOffset = *reinterpret_cast<const std::int32_t*>(m_address + offset);
            return address(m_address + relativeOffset + instructionLength);
        }


        [[nodiscard]] auto deref(const std::span<const uintptr> offsets) const -> address {
            if (!m_address) return invalid_address();
            auto addr = m_address;
            for (const auto& offset : offsets) {
                if (!addr) return invalid_address();
                addr = *reinterpret_cast<uintptr*>(addr);
                addr += offset;
            }
            return address(addr);
        }

        [[nodiscard]] auto deref() const -> address {
            if (!m_address) return invalid_address();
            return address(*reinterpret_cast<uintptr*>(m_address));
        }

        [[nodiscard]] auto operator[](const unsigned int index) const -> address {
            const auto entry_address = m_address + (static_cast<uintptr>(index) * sizeof(uintptr));
            return address(*reinterpret_cast<uintptr*>(entry_address));
        }

        [[nodiscard]] constexpr explicit operator bool() const noexcept {
            return m_address != 0;
        }

        [[nodiscard]] constexpr explicit operator uintptr() const noexcept {
            return m_address;
        }

        [[nodiscard]] constexpr auto operator+(const std::ptrdiff_t offset) const noexcept -> address {
            if (!m_address) return invalid_address();
            return address(m_address + offset);
        }

        [[nodiscard]] constexpr auto operator-(const std::ptrdiff_t offset) const noexcept -> address {
            if (!m_address) return invalid_address();
            return address(m_address - offset);
        }

    private:
        static constexpr auto invalid_address() noexcept -> address {
            return address();
        }
        uintptr m_address;
    };
}
