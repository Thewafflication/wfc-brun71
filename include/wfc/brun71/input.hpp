// The keyboard input statements of BASIC PDS 7.1: the line editor of INPUT
// and LINE INPUT, and how INPUT splits the line it read into fields.
//
// INPUT [;] ["prompt" {; | ,}] variable [, variable ...]
// LINE INPUT [;] ["prompt";] variable$
//
// The statement prints its prompt (INPUT adds "? " after a prompt followed by
// a semicolon, or alone), then the user types a line: the characters show at
// the cursor, editing keys move it or change the line, and Enter ends it. INPUT
// then splits the line at its commas; when the number of fields or a number is
// wrong it prints "Redo from start" and asks again.
#pragma once

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

#include "wfc/brun71/keyboard.hpp"
#include "wfc/brun71/screen.hpp"

namespace wfc::brun71 {

// What INPUT prints before it asks again.
inline constexpr std::string_view kRedoFromStart = "Redo from start";

// The line the user types, shown on the screen at the cursor.
class LineEditor {
public:
    // The longest line a user can type; further characters are refused.
    static constexpr std::size_t kLimit = 255;

    explicit LineEditor(TextScreen& screen);

    // Takes one key. Enter returns true and leaves the cursor after the line.
    // The host decides whether to move to the next line.
    bool key(Key key);

    // The bytes typed (code page 437).
    const std::string& text() const noexcept { return text_; }

private:
    struct Position {
        int row;
        int column;
    };

    Position position(std::size_t offset) const;
    bool visible(int row) const;
    void move_to(std::size_t offset);
    void redraw(std::size_t from, std::size_t old_size);
    void type(char character);
    void erase(std::size_t from, std::size_t count);
    void edit(std::uint8_t scan_code);

    TextScreen& screen_;
    std::string text_;
    int origin_row_;
    int origin_column_;
    bool starts_on_soft_key_row_;
    std::size_t cursor_ = 0;
    bool insert_ = false;
};

// One field of an INPUT line.
struct InputField {
    std::string text;
    // In quotes: kept as typed, commas and blanks included.
    bool quoted = false;
};

// Splits an INPUT line at its commas. A field is either quoted ("...",
// followed only by blanks before the next comma) or the text up to the next
// comma with the blanks around it removed. A line with text after a closing
// quote gives nullopt.
std::optional<std::vector<InputField>> split_input(std::string_view line);

// The number an INPUT field holds: blanks around it, a sign, decimal digits
// with a point and an exponent (E or D), or &H hexadecimal and &O (or &)
// octal digits, then at most one type suffix (! # % &). An empty field is 0.
// nullopt when the field is not a number.
std::optional<double> parse_input_number(std::string_view field);

}  // namespace wfc::brun71
