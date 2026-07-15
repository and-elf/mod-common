#include "branding/common/Brand.h"
#include "branding/common/Rng.h"
#include "branding/common/Clock.h"

#include <cstdint>
#include <gtest/gtest.h>

using Branding::BrandId;
using Branding::ActivitySource;
using Branding::RoleContribution;

namespace
{
    // The BrandId set is persisted as a bitmask index into a uint32_t (see the knowledge mask in
    // mod-branding). If the taxonomy ever grows past 32 entries the persistence layout breaks.
    TEST(BrandTaxonomy, FitsInThirtyTwoBitMask)
    {
        EXPECT_LE(static_cast<uint32_t>(BrandId::COUNT), 32u);
    }

    // Order is stable and load-bearing: ids are persisted, so the first classic schools must keep
    // their numeric values. Guarding a couple of anchors catches accidental reordering.
    TEST(BrandTaxonomy, StableAnchorValues)
    {
        EXPECT_EQ(static_cast<uint8_t>(BrandId::Fire), 0u);
        EXPECT_EQ(static_cast<uint8_t>(BrandId::Frost), 1u);
        EXPECT_EQ(static_cast<uint8_t>(BrandId::Physical), 6u);
    }

    TEST(BrandTaxonomy, SupportingEnumsNonEmpty)
    {
        EXPECT_GT(static_cast<uint32_t>(ActivitySource::COUNT), 0u);
        EXPECT_GT(static_cast<uint32_t>(RoleContribution::COUNT), 0u);
        EXPECT_EQ(static_cast<uint8_t>(RoleContribution::None), 0u);
    }

    // A minimal IRng implementation to prove the interface is usable and header-complete.
    class SequenceRng : public Branding::IRng
    {
    public:
        uint32_t Next(uint32_t bound) override
        {
            return bound == 0 ? 0u : _next % bound;
        }

        uint32_t _next = 3;
    };

    TEST(RngInterface, HonoursBoundAndZero)
    {
        SequenceRng rng;
        EXPECT_EQ(rng.Next(0), 0u);
        EXPECT_LT(rng.Next(2), 2u);
    }

    class FixedClock : public Branding::IClock
    {
    public:
        uint64_t NowUnix() const override { return 1234567890ull; }
    };

    TEST(ClockInterface, ReturnsInjectedTime)
    {
        FixedClock clock;
        EXPECT_EQ(clock.NowUnix(), 1234567890ull);
    }
}
