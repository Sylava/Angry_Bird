#ifndef SIEGE_LAB_ENTITY_ID_H_
#define SIEGE_LAB_ENTITY_ID_H_

#include <cstdint>

// Defines entity identifiers using a slot index and a generation.

namespace siege_lab
{
    struct EntityId
    {
        int slot = -1;
        std::uint64_t generation = 0;
    };
}

#endif  // SIEGE_LAB_ENTITY_ID_H_
