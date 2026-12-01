#include "pch.h"

#include "block.h"

namespace
{
    class TestBlock : public siege_lab::Block
    {
    public:
        void Draw() override
        {
        }
    };
}

TEST(Block, ColliderIsLinkedToOwnBody)
{
    TestBlock block;

    EXPECT_EQ(block.GetBox().body, &block.GetBody());
}