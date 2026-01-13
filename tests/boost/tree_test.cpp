#include <boost/test/unit_test.hpp>
#include <sstream>
#include <iostream>
#include "../../sd/tree/tree.hpp"

BOOST_AUTO_TEST_SUITE(FullBinarySuite)

BOOST_AUTO_TEST_CASE(InsertAndIsFull)
{
    FBT t;
    // single node is full (leaf)
    t.insert(1);
    BOOST_TEST(t.isFull() == true);

    // add second node -> root has only left child -> not full
    t.insert(2);
    BOOST_TEST(t.isFull() == false);

    // add third node -> root has two children -> full again
    t.insert(3);
    BOOST_TEST(t.isFull() == true);
}

BOOST_AUTO_TEST_CASE(TraversalsAndSearch)
{
    FBT t;
    t.insert(1);
    t.insert(2);
    t.insert(3);

    // print functions shouldn't throw and should produce output
    std::stringstream buf;
    auto old = std::cout.rdbuf(buf.rdbuf());
    t.print_inorder();
    t.print_preorder();
    t.print_postorder();
    t.print_lvlorder();
    std::cout.rdbuf(old);

    std::string out = buf.str();
    BOOST_TEST(!out.empty());

    // search
    BOOST_TEST(t.search(2) != nullptr);
    BOOST_TEST(t.search(42) == nullptr);
}

BOOST_AUTO_TEST_CASE(AddTree)
{
    FBT a;
    a.insert(1);
    a.insert(2);
    a.insert(3);

    FBT b;
    b.insert(4);
    b.insert(5);

    a.addTree(b.getRoot());

    BOOST_TEST(a.search(4) != nullptr);
    BOOST_TEST(a.search(5) != nullptr);
}

BOOST_AUTO_TEST_SUITE_END()