#include "List.hpp"
#include "unit_test_framework.hpp"

TEST(test_empty_list) {
    List<int> list;
    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
    ASSERT_TRUE(list.begin() == list.end());

    list.clear();
    ASSERT_TRUE(list.empty());
}

TEST(test_push_front_and_back) {
    List<int> list;

    list.push_back(20);
    ASSERT_FALSE(list.empty());
    ASSERT_EQUAL(list.size(), 1);
    ASSERT_EQUAL(list.front(), 20);
    ASSERT_EQUAL(list.back(), 20);

    list.push_front(10);
    list.push_back(30);

    ASSERT_EQUAL(list.size(), 3);
    auto it = list.begin();
    ASSERT_EQUAL(*it++, 10);
    ASSERT_EQUAL(*it++, 20);
    ASSERT_EQUAL(*it++, 30);
    ASSERT_TRUE(it == list.end());

    list.front() = 100;
    list.back() = 300;
    ASSERT_EQUAL(*list.begin(), 100);
    ASSERT_EQUAL(*--list.end(), 300);
}

TEST(test_pop_and_reuse) {
    List<int> list;
    list.push_front(20);
    list.push_front(10);
    list.push_back(30);

    list.pop_front();
    ASSERT_EQUAL(list.size(), 2);
    ASSERT_EQUAL(list.front(), 20);
    ASSERT_EQUAL(*--list.end(), 30);

    list.pop_back();
    ASSERT_EQUAL(list.size(), 1);
    ASSERT_EQUAL(list.front(), 20);
    ASSERT_EQUAL(list.back(), 20);

    list.pop_back();
    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
    ASSERT_TRUE(list.begin() == list.end());

    list.push_back(40);
    ASSERT_EQUAL(list.front(), 40);
    ASSERT_EQUAL(list.back(), 40);

    list.pop_front();
    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);

    list.push_front(50);
    ASSERT_EQUAL(list.front(), 50);
    ASSERT_EQUAL(list.back(), 50);
}

TEST(test_clear_and_reuse) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    list.clear();
    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
    ASSERT_TRUE(list.begin() == list.end());

    list.clear();
    list.push_back(40);
    ASSERT_EQUAL(list.size(), 1);
    ASSERT_EQUAL(list.front(), 40);
    ASSERT_EQUAL(list.back(), 40);
}

TEST(test_iterator_operators) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);

    List<int>::Iterator a;
    List<int>::Iterator b;
    ASSERT_TRUE(a == b);
    ASSERT_FALSE(a != b);
    ASSERT_TRUE(a != list.end());

    auto it = list.begin();
    auto same = it;
    ASSERT_TRUE(it == same);

    *it = 15;
    ASSERT_EQUAL(list.front(), 15);

    auto old = it++;
    ASSERT_EQUAL(*old, 15);
    ASSERT_EQUAL(*it, 20);
    ASSERT_TRUE(it != same);
    ASSERT_FALSE(it == same);

    ASSERT_EQUAL(*++it, 30);
    ASSERT_EQUAL(*it, 30);

    old = it--;
    ASSERT_EQUAL(*old, 30);
    ASSERT_EQUAL(*it, 20);

    ASSERT_EQUAL(*--it, 15);
    ASSERT_TRUE(it == list.begin());

    it = list.end();
    ASSERT_EQUAL(*--it, 30);
}

TEST(test_iterator_arrow) {
    struct Item {
        int value;
    };

    List<Item> list;
    list.push_back(Item{10});

    auto it = list.begin();
    ASSERT_EQUAL(it->value, 10);
    it->value = 20;
    ASSERT_EQUAL(list.front().value, 20);
}

TEST(test_insert_positions) {
    List<int> list;

    auto inserted = list.insert(list.end(), 20);
    ASSERT_TRUE(inserted == list.begin());
    ASSERT_EQUAL(*inserted, 20);
    ASSERT_EQUAL(list.front(), 20);
    ASSERT_EQUAL(list.back(), 20);
    ASSERT_EQUAL(list.size(), 1);

    inserted = list.insert(list.begin(), 10);
    ASSERT_TRUE(inserted == list.begin());
    ASSERT_EQUAL(*inserted, 10);

    inserted = list.insert(list.end(), 40);
    ASSERT_EQUAL(*inserted, 40);
    ASSERT_EQUAL(list.back(), 40);

    auto position = list.begin();
    ++position;
    ++position;
    inserted = list.insert(position, 30);
    ASSERT_EQUAL(*inserted, 30);
    ASSERT_EQUAL(*position, 40);
    ASSERT_EQUAL(list.size(), 4);

    auto it = list.begin();
    for (int expected = 10; expected <= 40; expected += 10) {
        ASSERT_TRUE(it != list.end());
        ASSERT_EQUAL(*it, expected);
        ++it;
    }
    ASSERT_TRUE(it == list.end());

    it = list.end();
    for (int expected = 40; expected >= 10; expected -= 10) {
        --it;
        ASSERT_EQUAL(*it, expected);
    }
    ASSERT_TRUE(it == list.begin());
}

TEST(test_erase_positions) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);
    list.push_back(30);
    list.push_back(40);

    auto middle = list.begin();
    ++middle;
    auto next = list.erase(middle);
    ASSERT_EQUAL(*next, 30);
    ASSERT_EQUAL(list.size(), 3);

    auto previous = next;
    --previous;
    ASSERT_EQUAL(*previous, 10);

    next = list.erase(list.begin());
    ASSERT_TRUE(next == list.begin());
    ASSERT_EQUAL(*next, 30);
    ASSERT_EQUAL(list.size(), 2);

    auto last = list.end();
    --last;
    next = list.erase(last);
    ASSERT_TRUE(next == list.end());
    ASSERT_EQUAL(list.back(), 30);
    ASSERT_EQUAL(list.size(), 1);

    next = list.erase(list.begin());
    ASSERT_TRUE(next == list.end());
    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
    ASSERT_TRUE(list.begin() == list.end());

    list.push_back(50);
    ASSERT_EQUAL(list.front(), 50);
    ASSERT_EQUAL(list.back(), 50);
}

TEST(test_copy_constructor) {
    List<int> original;
    original.push_back(10);
    original.push_back(20);

    List<int> copy(original);
    ASSERT_EQUAL(copy.size(), 2);
    ASSERT_EQUAL(copy.front(), 10);
    ASSERT_EQUAL(copy.back(), 20);

    copy.front() = 99;
    copy.pop_back();
    ASSERT_EQUAL(original.front(), 10);
    ASSERT_EQUAL(original.back(), 20);
    ASSERT_EQUAL(original.size(), 2);

    original.clear();
    ASSERT_EQUAL(copy.front(), 99);
    ASSERT_EQUAL(copy.size(), 1);

    List<int> empty;
    List<int> empty_copy(empty);
    ASSERT_TRUE(empty_copy.empty());
    ASSERT_EQUAL(empty_copy.size(), 0);

    empty_copy.push_back(30);
    ASSERT_TRUE(empty.empty());
    ASSERT_EQUAL(empty_copy.front(), 30);
}

TEST(test_copy_assignment) {
    List<int> source;
    source.push_back(10);
    source.push_back(20);

    List<int> destination;
    destination.push_back(99);

    List<int> &result = (destination = source);
    ASSERT_TRUE(&result == &destination);
    ASSERT_EQUAL(destination.size(), 2);
    ASSERT_EQUAL(destination.front(), 10);
    ASSERT_EQUAL(destination.back(), 20);

    source.clear();
    ASSERT_EQUAL(destination.size(), 2);
    ASSERT_EQUAL(destination.front(), 10);
    ASSERT_EQUAL(destination.back(), 20);

    // Assign an empty list to a nonempty list.
    destination = source;
    ASSERT_TRUE(destination.empty());
    ASSERT_EQUAL(destination.size(), 0);

    // Assign a nonempty list to an empty list.
    source.push_back(30);
    destination = source;
    destination.front() = 40;
    ASSERT_EQUAL(source.front(), 30);
    ASSERT_EQUAL(destination.front(), 40);

    List<int> empty;
    destination.clear();
    destination = empty;
    ASSERT_TRUE(destination.empty());
}

TEST(test_self_assignment) {
    List<int> list;
    list.push_back(10);
    list.push_back(20);

    List<int> &alias = list;
    list = alias;

    ASSERT_EQUAL(list.size(), 2);
    ASSERT_EQUAL(list.front(), 10);
    ASSERT_EQUAL(list.back(), 20);

    list.clear();
    list = alias;
    ASSERT_TRUE(list.empty());
    ASSERT_EQUAL(list.size(), 0);
}

TEST_MAIN()