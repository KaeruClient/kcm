#include <iostream>

#include "address.hpp"

struct DummyPlayer {
    int hp = 100;
    int mp = 50;
};

int main() {
    std::cout << "=== kcm::address Feature Demonstration ===\n\n";

    // 1. Constructing address object and casting via as<T>()
    DummyPlayer player{ 250, 80 };
    kcm::address player_addr(&player);

    std::cout << "[1] Type Casting (as<T>())\n";
    std::cout << "  Address: 0x" << std::hex << static_cast<std::uintptr_t>(player_addr) << std::dec << "\n";
    std::cout << "  Player HP: " << player_addr.as<DummyPlayer*>()->hp << "\n\n";

    // 2. Pointer arithmetic (+ operator and offsetof)
    std::cout << "[2] Offset Addition (+ Operator)\n";
    kcm::address mp_addr = player_addr + offsetof(DummyPlayer, mp);
    std::cout << "  Player MP: " << *mp_addr.as<int*>() << "\n\n";

    // 3. Pointer array indexing (operator[])
    std::cout << "[3] Pointer Array Indexing (operator[])\n";
    int val1 = 10, val2 = 20, val3 = 30;
    std::uintptr_t ptr_array[] = {
        reinterpret_cast<std::uintptr_t>(&val1),
        reinterpret_cast<std::uintptr_t>(&val2),
        reinterpret_cast<std::uintptr_t>(&val3)
    };

    kcm::address array_addr(ptr_array);
    std::cout << "  Index 0: " << *array_addr[0].as<int*>() << "\n";
    std::cout << "  Index 1: " << *array_addr[1].as<int*>() << "\n";
    std::cout << "  Index 2: " << *array_addr[2].as<int*>() << "\n\n";

    // 4. Pointer dereferencing (deref)
    std::cout << "[4] Pointer Dereferencing & Offsets (deref)\n";
    int target_value = 999;
    int* p1 = &target_value;
    int** p2 = &p1;

    // Resolving double pointers using deref()
    kcm::address base_ptr(&p2);
    kcm::address resolved_addr = base_ptr.deref().deref();
    std::cout << "  Resolved Value: " << *resolved_addr.as<int*>() << "\n\n";

    // 5. RIP-relative address calculation (rip)
    std::cout << "[5] RIP-Relative Resolution (rip)\n";
    // Mocking an instruction: [4-byte relative displacement (0x10)] + [3 trailing instruction bytes]
    struct {
        std::int32_t rel_offset = 0x10;
        std::uint8_t dummy_bytes[3] = { 0 };
    } mock_instruction;

    kcm::address inst_addr(&mock_instruction);
    // offset = 0, total instruction length = 7 bytes
    kcm::address target_rip = inst_addr.rip(0, 7);

    std::cout << "  Instruction Address : 0x" << std::hex << static_cast<std::uintptr_t>(inst_addr) << "\n";
    std::cout << "  Calculated RIP Target: 0x" << static_cast<std::uintptr_t>(target_rip) << std::dec << "\n";

    return 0;
}