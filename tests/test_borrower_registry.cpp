#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

#include "Borrower.h"
#include "BorrowerRegistry.h"

// Registration (#3)
TEST(BorrowerRegistryTest, RegistersNewBorrower)
{
    BorrowerRegistry registry;
    registry.registerBorrower(Borrower("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student));
    EXPECT_EQ(registry.size(), 1u);
    EXPECT_TRUE(registry.contains("U1001"));
}

TEST(BorrowerRegistryTest, RejectsDuplicateId)
{
    BorrowerRegistry registry;
    registry.registerBorrower(Borrower("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student));
    EXPECT_THROW(
        registry.registerBorrower(Borrower("U1001", "Someone Else", "else@umb.edu", BorrowerType::Faculty)),
        std::runtime_error
    );
    EXPECT_EQ(registry.size(), 1u);
    EXPECT_EQ(registry.findById("U1001")->getName(), "Ana Lee");
}

// Lookup (#11)
TEST(BorrowerRegistryTest, FindByIdReturnsLiveRecord)
{
    BorrowerRegistry registry;
    registry.registerBorrower(Borrower("F2001", "Dr. Kim", "kim@umb.edu", BorrowerType::Faculty));

    Borrower* borrower = registry.findById("F2001");
    ASSERT_NE(borrower, nullptr);
    EXPECT_TRUE(borrower->isFaculty());

    // Changes through the pointer are visible on the next lookup.
    borrower->setStatus(BorrowerStatus::Suspended);
    EXPECT_FALSE(registry.findById("F2001")->isEligible());
}

TEST(BorrowerRegistryTest, FindByIdReturnsNullptrWhenMissing)
{
    BorrowerRegistry registry;
    EXPECT_EQ(registry.findById("NOPE"), nullptr);

    const BorrowerRegistry& readOnly = registry;
    EXPECT_EQ(readOnly.findById("NOPE"), nullptr);
}

TEST(BorrowerRegistryTest, PointerStaysValidAfterMoreRegistrations)
{
    BorrowerRegistry registry;
    registry.registerBorrower(Borrower("U1001", "Ana Lee", "ana@umb.edu", BorrowerType::Student));
    Borrower* first = registry.findById("U1001");

    for (int i = 0; i < 50; ++i)
    {
        std::string id = "U2" + std::to_string(i);
        registry.registerBorrower(Borrower(id, "Extra", "extra@umb.edu", BorrowerType::Student));
    }

    EXPECT_EQ(first, registry.findById("U1001"));
    EXPECT_EQ(first->getName(), "Ana Lee");
}
