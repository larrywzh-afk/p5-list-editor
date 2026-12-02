#include "TextBuffer.hpp"
#include "unit_test_framework.hpp"

using namespace std;

// Builds a buffer containing s with the cursor at the first character.
static TextBuffer make(const string &s) {
    TextBuffer b;
    for (char c : s) { b.insert(c); }
    while (b.backward()) {}
    return b;
}

static void check_pos(const TextBuffer &b, int row, int col, int idx) {
    ASSERT_EQUAL(b.get_row(), row);
    ASSERT_EQUAL(b.get_column(), col);
    ASSERT_EQUAL(b.get_index(), idx);
}

TEST(test_empty) {
    TextBuffer b;
    check_pos(b, 1, 0, 0);
    ASSERT_EQUAL(b.size(), 0);
    ASSERT_FALSE(b.forward());
    ASSERT_FALSE(b.backward());
    ASSERT_FALSE(b.remove());
    ASSERT_FALSE(b.up());
    ASSERT_FALSE(b.down());
    b.move_to_row_start();
    b.move_to_row_end();
    b.move_to_column(5);
    check_pos(b, 1, 0, 0);
}

TEST(test_insert_newline_updates_position) {
    TextBuffer b;
    b.insert('a');
    b.insert('\n');
    check_pos(b, 2, 0, 2);
    b.insert('b');
    check_pos(b, 2, 1, 3);
    ASSERT_EQUAL(b.stringify(), "a\nb");
    ASSERT_EQUAL(b.size(), 3);
}

TEST(test_insert_in_middle_keeps_cursor) {
    TextBuffer b = make("ac");
    b.forward();
    b.insert('b');
    ASSERT_EQUAL(b.data_at_cursor(), 'c');
    check_pos(b, 1, 2, 2);
    ASSERT_EQUAL(b.stringify(), "abc");
}

TEST(test_insert_newline_in_middle) {
    TextBuffer b = make("abcd");
    b.forward();
    b.forward();
    b.insert('\n');
    ASSERT_EQUAL(b.data_at_cursor(), 'c');
    check_pos(b, 2, 0, 3);
    b.move_to_row_end();
    check_pos(b, 2, 2, 5);
}

TEST(test_forward_backward_across_newline) {
    TextBuffer b = make("ab\ncd");
    b.forward();
    b.forward();
    check_pos(b, 1, 2, 2);
    ASSERT_EQUAL(b.data_at_cursor(), '\n');
    b.forward();
    check_pos(b, 2, 0, 3);
    b.forward();
    b.forward();
    ASSERT_TRUE(b.is_at_end());
    check_pos(b, 2, 2, 5);
    ASSERT_FALSE(b.forward());
    check_pos(b, 2, 2, 5);
    b.backward();
    b.backward();
    b.backward();
    check_pos(b, 1, 2, 2);
    ASSERT_EQUAL(b.data_at_cursor(), '\n');
}

TEST(test_backward_from_blank_line) {
    TextBuffer b = make("a\n\nb");
    b.forward();
    b.forward();
    b.forward();
    check_pos(b, 3, 0, 3);
    b.backward();
    check_pos(b, 2, 0, 2);
    b.backward();
    check_pos(b, 1, 1, 1);
}

TEST(test_backward_at_start) {
    TextBuffer b = make("x");
    ASSERT_FALSE(b.backward());
    check_pos(b, 1, 0, 0);
}

TEST(test_remove_middle) {
    TextBuffer b = make("abc");
    b.forward();
    ASSERT_TRUE(b.remove());
    ASSERT_EQUAL(b.data_at_cursor(), 'c');
    check_pos(b, 1, 1, 1);
    ASSERT_EQUAL(b.stringify(), "ac");
    ASSERT_EQUAL(b.size(), 2);
}

TEST(test_remove_last_goes_to_end) {
    TextBuffer b = make("ab");
    b.forward();
    ASSERT_TRUE(b.remove());
    ASSERT_TRUE(b.is_at_end());
    check_pos(b, 1, 1, 1);
    ASSERT_FALSE(b.remove());
}

TEST(test_remove_newline_joins_rows) {
    TextBuffer b = make("ab\ncd");
    b.forward();
    b.forward();
    ASSERT_TRUE(b.remove());
    ASSERT_EQUAL(b.stringify(), "abcd");
    ASSERT_EQUAL(b.data_at_cursor(), 'c');
    check_pos(b, 1, 2, 2);
}

TEST(test_remove_all) {
    TextBuffer b = make("abc");
    while (b.remove()) {}
    ASSERT_EQUAL(b.stringify(), "");
    ASSERT_TRUE(b.is_at_end());
    check_pos(b, 1, 0, 0);
}

TEST(test_move_to_row_start_end) {
    TextBuffer b = make("ab\ncde\nf");
    b.down();
    b.forward();
    check_pos(b, 2, 1, 4);
    b.move_to_row_start();
    check_pos(b, 2, 0, 3);
    b.move_to_row_start();
    check_pos(b, 2, 0, 3);
    b.move_to_row_end();
    check_pos(b, 2, 3, 6);
    ASSERT_EQUAL(b.data_at_cursor(), '\n');
    b.move_to_row_end();
    check_pos(b, 2, 3, 6);
}

TEST(test_move_to_row_end_last_row) {
    TextBuffer b = make("ab\ncd");
    b.down();
    b.move_to_row_end();
    ASSERT_TRUE(b.is_at_end());
    check_pos(b, 2, 2, 5);
}

TEST(test_move_to_column) {
    TextBuffer b = make("abcd\nef");
    b.move_to_column(2);
    check_pos(b, 1, 2, 2);
    b.move_to_column(0);
    check_pos(b, 1, 0, 0);
    b.move_to_column(4);
    check_pos(b, 1, 4, 4);
    ASSERT_EQUAL(b.data_at_cursor(), '\n');
    b.move_to_column(99);
    check_pos(b, 1, 4, 4);
    b.move_to_column(1);
    check_pos(b, 1, 1, 1);
}

TEST(test_move_to_column_last_row_too_big) {
    TextBuffer b = make("a\nbc");
    b.down();
    b.move_to_column(10);
    ASSERT_TRUE(b.is_at_end());
    check_pos(b, 2, 2, 4);
}

TEST(test_down_and_up_keep_column) {
    TextBuffer b = make("abcd\nefgh\nijkl");
    b.move_to_column(2);
    ASSERT_TRUE(b.down());
    check_pos(b, 2, 2, 7);
    ASSERT_EQUAL(b.data_at_cursor(), 'g');
    ASSERT_TRUE(b.down());
    check_pos(b, 3, 2, 12);
    ASSERT_FALSE(b.down());
    check_pos(b, 3, 2, 12);
    ASSERT_TRUE(b.up());
    check_pos(b, 2, 2, 7);
    ASSERT_TRUE(b.up());
    check_pos(b, 1, 2, 2);
    ASSERT_FALSE(b.up());
    check_pos(b, 1, 2, 2);
}

TEST(test_down_to_shorter_row) {
    TextBuffer b = make("abcd\nx\nabcd");
    b.move_to_column(3);
    ASSERT_TRUE(b.down());
    check_pos(b, 2, 1, 6);
    ASSERT_EQUAL(b.data_at_cursor(), '\n');
    ASSERT_TRUE(b.down());
    check_pos(b, 3, 1, 8);
}

TEST(test_up_to_shorter_row) {
    TextBuffer b = make("x\nabcd");
    b.down();
    b.move_to_column(3);
    ASSERT_TRUE(b.up());
    check_pos(b, 1, 1, 1);
    ASSERT_EQUAL(b.data_at_cursor(), '\n');
}

TEST(test_down_last_row_unchanged_position) {
    TextBuffer b = make("ab\ncdef");
    b.down();
    b.move_to_column(1);
    ASSERT_FALSE(b.down());
    check_pos(b, 2, 1, 4);
    ASSERT_EQUAL(b.data_at_cursor(), 'd');
}

TEST(test_down_into_empty_last_row) {
    TextBuffer b = make("ab\n");
    b.forward();
    ASSERT_TRUE(b.down());
    ASSERT_TRUE(b.is_at_end());
    check_pos(b, 2, 0, 3);
    ASSERT_TRUE(b.up());
    check_pos(b, 1, 0, 0);
}

TEST(test_up_down_with_blank_lines) {
    TextBuffer b = make("ab\n\ncd");
    b.move_to_column(2);
    ASSERT_TRUE(b.down());
    check_pos(b, 2, 0, 3);
    ASSERT_TRUE(b.down());
    check_pos(b, 3, 0, 4);
    ASSERT_TRUE(b.up());
    ASSERT_TRUE(b.up());
    check_pos(b, 1, 0, 0);
}

TEST(test_get_index_at_end) {
    TextBuffer b = make("abc");
    while (b.forward()) {}
    ASSERT_EQUAL(b.get_index(), b.size());
}

TEST_MAIN()
