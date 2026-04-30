#include "List.hpp"
#include "unit_test_framework.hpp"

using namespace std;

TEST(test_simple_push_and_pop) {
    List<int> l1;
    ASSERT_TRUE(l1.empty());
    // test push_back() with nothing originally in list
    l1.push_back(1);
    ASSERT_FALSE(l1.empty());
    // test pop_front() with 1 element in list
    l1.pop_front();
    ASSERT_TRUE(l1.empty());
    // test push_front() with nothing originally in list
    l1.push_front(2);
    ASSERT_FALSE(l1.empty());
    // test pop_back() with nothing originally in list
    l1.pop_back();
    ASSERT_TRUE(l1.empty());
}

TEST(test_push_and_pop_back) {
    List<int> l2;
    l2.push_back(2);
    l2.push_back(1);
    l2.push_back(1000);
    l2.push_back(0);
    ASSERT_EQUAL(l2.back(), 0);
    ASSERT_EQUAL(l2.front(), 2);
    ASSERT_EQUAL(l2.size(), 4);
    l2.pop_back();
    ASSERT_EQUAL(l2.back(), 1000);
    ASSERT_EQUAL(l2.front(), 2);
    ASSERT_EQUAL(l2.size(), 3);
    l2.pop_back();
    ASSERT_EQUAL(l2.back(), 1);
    ASSERT_EQUAL(l2.front(), 2);
    ASSERT_EQUAL(l2.size(), 2);
    l2.pop_back();
    ASSERT_EQUAL(l2.back(), 2);
    ASSERT_EQUAL(l2.front(), 2);
    ASSERT_EQUAL(l2.size(), 1);
    l2.pop_back();
    ASSERT_EQUAL(l2.size(), 0);
    ASSERT_TRUE(l2.empty());
}

TEST(test_push_and_pop_front) {
    List<int> l3;
    l3.push_front(8);
    l3.push_front(2);
    l3.push_front(10);
    l3.push_front(0);
    l3.push_front(-9);
    ASSERT_EQUAL(l3.back(), 8);
    ASSERT_EQUAL(l3.front(), -9);
    ASSERT_EQUAL(l3.size(), 5);
    l3.pop_front();
    ASSERT_EQUAL(l3.back(), 8);
    ASSERT_EQUAL(l3.front(), 0);
    ASSERT_EQUAL(l3.size(), 4);
    l3.pop_front();
    ASSERT_EQUAL(l3.back(), 8);
    ASSERT_EQUAL(l3.front(), 10);
    ASSERT_EQUAL(l3.size(), 3);
    l3.pop_front();
    ASSERT_EQUAL(l3.back(), 8);
    ASSERT_EQUAL(l3.front(), 2);
    ASSERT_EQUAL(l3.size(), 2);
    l3.pop_front();
    ASSERT_EQUAL(l3.back(), 8);
    ASSERT_EQUAL(l3.front(), 8);
    ASSERT_EQUAL(l3.size(), 1);
    l3.pop_front();
    ASSERT_EQUAL(l3.size(), 0);
    ASSERT_TRUE(l3.empty());
}

TEST(test_equal_operator) {
    List<int> l4;
    l4.push_front(2);
    l4.push_front(1);
    l4.push_back(3);
    l4.push_back(4);
    List<int> l5 = l4;
    ASSERT_EQUAL(l5.front(), 1);
    ASSERT_EQUAL(l5.back(), 4);
    ASSERT_EQUAL(l5.size(), 4);
    l5.pop_back();
    ASSERT_EQUAL(l5.back(), 3);
    ASSERT_EQUAL(l5.size(), 3);
    ASSERT_EQUAL(l4.back(), 4);
    ASSERT_EQUAL(l4.size(), 4);
}

TEST(test_begin_and_end) {
    List<int> l6;
    // check beginning and end iterators of empty list
    ASSERT_EQUAL(l6.begin(), l6.end());
    // check beginning and end iterators of list with 1 element
    l6.push_back(1);
    auto it1 = l6.begin();
    auto it2 = l6.end();
    ASSERT_NOT_EQUAL(it1, it2);
    ASSERT_EQUAL(*it1, 1);
}

TEST(test_postfix_and_dereference_operator) {
    List<int> l1;
    l1.push_back(1);
    l1.push_back(2);
    l1.push_back(3);
    l1.push_back(4);
    auto it1 = l1.begin();
    auto it2 = l1.end();
    ASSERT_EQUAL(*it1, 1);
    it1++;
    ASSERT_EQUAL(*it1, 2);
    it1++;
    ASSERT_EQUAL(*it1, 3);
    it1++;
    ASSERT_EQUAL(*it1, 4);
    it1++;
    ASSERT_EQUAL(it1, it2);

    auto it3 = l1.end();
    it3--;
    ASSERT_EQUAL(*it3, 4);
    it3--;
    ASSERT_EQUAL(*it3, 3);
    it3--;
    ASSERT_EQUAL(*it3, 2);
    it3--;
    ASSERT_EQUAL(*it3, 1);
}

TEST(test_postfix_and_prefix_operators) {
    List<int> l1;
    l1.push_back(1);
    l1.push_back(2);
    l1.push_back(3);
    l1.push_back(4);
    auto it1 = l1.begin();
    auto it2 = it1++;
    ASSERT_EQUAL(*it2, 1);
    it1 = l1.begin();
    auto it3 = ++it1;
    ASSERT_EQUAL(*it3, 2);

    auto it4 = l1.end();
    auto it5 = l1.end();
    auto it6 = it4--;
    ASSERT_EQUAL(it6, it5);

    auto it7 = l1.end();
    auto it8 = --it7;
    ASSERT_EQUAL(*it8, 4);
}

TEST(test_equals_and_does_not_equal_operators) {
    List<int> l1;
    l1.push_back(1);
    l1.push_back(2);
    l1.push_back(3);
    l1.push_back(4);
    auto it1 = l1.begin();
    auto it2 = l1.end();
    int x = 0;
    if (it1 != it2) {
        x = 1;
    }
    ASSERT_EQUAL(x, 1);
    ++it1;
    ++it1;
    ++it1;
    ++it1;
    if (it1 == it2) {
        x = 2;
    }
    ASSERT_EQUAL(x, 2);
}

TEST(test_erase) {
    List<int> l1;
    l1.push_back(1);
    l1.push_back(2);
    l1.push_back(3);
    l1.push_back(4);

    auto it1_before = l1.begin();
    auto it1_after = l1.erase(it1_before);
    ASSERT_EQUAL(l1.front(), 2);
    ASSERT_EQUAL(*it1_after, 2);
    it1_after++;
    auto it1_after_2 = l1.erase(it1_after);
    ASSERT_EQUAL(l1.front(), 2);
    ASSERT_EQUAL(*it1_after_2, 4);

    List<int> l2;
    l2.push_back(1);
    l2.push_back(2);
    l2.push_back(3);
    l2.push_back(4);

    auto it2_before = l2.end();
    it2_before--;
    auto it2_after = l2.erase(it2_before);
    ASSERT_EQUAL(it2_after, l2.end());
    ASSERT_EQUAL(l2.back(), 3);
    ASSERT_EQUAL(l2.size(), 3);
}

TEST(test_insert) {
    List<int> l1;
    l1.push_back(1);
    l1.push_back(2);
    l1.push_back(3);
    l1.push_back(4);
    auto it1_before = l1.begin();
    auto it1_after = l1.insert(it1_before, 5);
    ASSERT_EQUAL(l1.front(), 5);
    ASSERT_EQUAL(*it1_after, 5);

    List<int> l2;
    l2.push_back(1);
    l2.push_back(2);
    l2.push_back(3);
    l2.push_back(4);

    auto it2_before = l2.end();
    it2_before--;

    auto it2_after = l2.insert(it2_before, 6);

    ASSERT_EQUAL(*it2_after, 6);

    auto next = it2_after;
    next++;
    ASSERT_EQUAL(*next, 4);

    next++;
    ASSERT_EQUAL(next, l2.end());

    List<int> l3;
    auto it3_before = l3.begin();
    auto it3_after = l3.insert(it3_before, 1);
    ASSERT_EQUAL(l3.front(), 1);
    ASSERT_EQUAL(*it3_after, 1);
    auto it_next = it3_after;
    ++it_next;
    ASSERT_EQUAL(it_next, l3.end());
}

TEST_MAIN()
