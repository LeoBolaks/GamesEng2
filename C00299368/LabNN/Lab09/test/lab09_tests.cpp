// Lab 09 - ISP on a game inventory


#include <gtest/gtest.h>
#include <string>
#include "inventory.hpp"

struct Row {
    std::string name;
    int         qty;
    int         weight;
    AddResult   expected;
    std::string label;
};

class ISPFixture : public ::testing::TestWithParam<Row> {
protected:
    Inventory inv;
    void SetUp() override { inv.clear(); }
};

TEST_P(ISPFixture, Behaves) {
    Row r = GetParam();
    EXPECT_EQ(inv.addItem(r.name, r.qty, r.weight), r.expected) << r.label;
}

// -------- Each Choice: one row per block per characteristic --------
INSTANTIATE_TEST_SUITE_P(EachChoice, ISPFixture, ::testing::Values(
    Row{ "",        10,  500,  AddResult::EMPTY_NAME,    "EC.name.empty"    },
    Row{ "sword",   -1,  500,  AddResult::NEGATIVE_QTY,  "EC.qty.negative"  },
    Row{ "sword",  500,  500,  AddResult::OK,            "EC.qty.mid"       },
    Row{ "sword",  500,  500,  AddResult::DUPLICATE,   "EC.duplicate"       },
    Row{ "sword", 2000,  500,  AddResult::QTY_TOO_LARGE, "EC.qty.huge"      },
    Row{ "sword",  500, 200000,AddResult::TOO_HEAVY,     "EC.weight.huge"   },
    // TODO: add rows for at least: whitespace-only name, weight boundary near 100000.
    Row{ "      ",  500, 500,  AddResult::EMPTY_NAME,   "EC.whitespace.name"},
    Row{ "sword", 500, 100000, AddResult::OK,           "EC.weight.boundary"}
));

// -------- Pairwise (six or more rows) --------
INSTANTIATE_TEST_SUITE_P(Pairwise, ISPFixture, ::testing::Values(
    // TODO: fill in at least six rows that cover every PAIR of blocks
    //       drawn from any two characteristics (name x qty, name x weight, qty x weight).
    // At minimum you should include a row with qty == 1000 (boundary) -
    // that row is what catches the faulty build.
    Row{ "shield",  500, 50000, AddResult::OK, "EC.name.normal" },
    Row{ "shield", 10000, 200000, AddResult::QTY_TOO_LARGE, "EC.qty.huge"},
    Row{"shield", -1, -1, AddResult::NEGATIVE_QTY, "EC.negative.qty"},

    Row{"     ", 500, 1000000, AddResult::EMPTY_NAME, "EC.name.empty"},
    Row{"", 500, -1, AddResult::EMPTY_NAME, "EC.name.empty"},

    Row{"    ", 10000, 500, AddResult::EMPTY_NAME, "EC.name.empty"},
    Row{"", -1, 500, AddResult::EMPTY_NAME, "EC.name.empty"}
));
