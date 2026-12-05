// The line editor of INPUT and how INPUT splits its line (input.hpp).
#include "wfc/brun71/input.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace wfc::brun71 {

namespace {

// BIOS editing scan codes shared with the keyboard translator.
constexpr std::uint8_t kHome = 71;
constexpr std::uint8_t kLeft = 75;
constexpr std::uint8_t kRight = 77;
constexpr std::uint8_t kEnd = 79;
constexpr std::uint8_t kInsert = 82;
constexpr std::uint8_t kDelete = 83;
constexpr std::uint8_t kCtrlLeft = 115;
constexpr std::uint8_t kCtrlRight = 116;
constexpr std::uint8_t kCtrlEnd = 117;

}  // namespace

LineEditor::LineEditor(TextScreen& screen)
    : screen_(screen),
      origin_row_(screen.csrlin()),
      origin_column_(screen.pos()),
      starts_on_soft_key_row_(screen.csrlin() > screen.view_bottom()) {
    if (starts_on_soft_key_row_) {
        // The first wrap goes from the reserved line to the viewport bottom.
        origin_row_ = screen.view_bottom() - 1;
    }
}

bool LineEditor::key(const Key key) {
    if (key.extended()) {
        edit(key.code);
        return false;
    }
    switch (key.character) {
        case 13:  // Enter
            move_to(text_.size());
            return true;
        case 8:  // Backspace, or Delete when already at the beginning.
            erase(cursor_ == 0U ? 0U : cursor_ - 1U, 1U);
            break;
        case 9: {  // Tab to the next eight-column stop.
            const int count = 8 - (position(cursor_).column - 1) % 8;
            for (int i = 0; i < count; ++i) {
                type(' ');
            }
            break;
        }
        case 21:  // Ctrl+U
        case 27:  // Esc
            erase(0U, text_.size());
            break;
        case 2:  // Ctrl+B
            edit(kCtrlLeft);
            break;
        case 5:  // Ctrl+E
            edit(kCtrlEnd);
            break;
        case 6:  // Ctrl+F
            edit(kCtrlRight);
            break;
        case 11:  // Ctrl+K
            edit(kHome);
            break;
        case 14:  // Ctrl+N
            edit(kEnd);
            break;
        case 18:  // Ctrl+R
            edit(kInsert);
            break;
        case 28:  // Ctrl+backslash
            edit(kRight);
            break;
        case 29:  // Ctrl+right bracket
            edit(kLeft);
            break;
        default:
            if (key.character >= 32) {
                type(static_cast<char>(key.character));
            }
            break;
    }
    return false;
}

void LineEditor::edit(const std::uint8_t scan_code) {
    switch (scan_code) {
        case kHome:
            move_to(0U);
            break;
        case kLeft:
            if (cursor_ > 0U) {
                move_to(cursor_ - 1U);
            }
            break;
        case kRight:
            if (cursor_ < text_.size()) {
                move_to(cursor_ + 1U);
            }
            break;
        case kEnd:
            move_to(text_.size());
            break;
        case kInsert:
            insert_ = !insert_;
            break;
        case kDelete:
            erase(cursor_, 1U);
            break;
        case kCtrlLeft: {
            std::size_t at = cursor_;
            while (at > 0U && text_[at - 1U] == ' ') {
                --at;
            }
            while (at > 0U && text_[at - 1U] != ' ') {
                --at;
            }
            move_to(at);
            break;
        }
        case kCtrlRight: {
            std::size_t at = cursor_;
            while (at < text_.size() && text_[at] != ' ') {
                ++at;
            }
            while (at < text_.size() && text_[at] == ' ') {
                ++at;
            }
            move_to(at);
            break;
        }
        case kCtrlEnd:
            erase(cursor_, text_.size() - cursor_);
            break;
        default:
            break;
    }
}

LineEditor::Position LineEditor::position(const std::size_t offset) const {
    const int cell = origin_column_ - 1 + static_cast<int>(offset);
    const int line = cell / screen_.columns();
    const int row = line == 0 && starts_on_soft_key_row_ ? screen_.rows()
                                                         : origin_row_ + line;
    return {row, cell % screen_.columns() + 1};
}

bool LineEditor::visible(const int row) const {
    return (row >= screen_.view_top() && row <= screen_.view_bottom()) ||
           (starts_on_soft_key_row_ && row == screen_.rows());
}

void LineEditor::move_to(const std::size_t offset) {
    cursor_ = offset;
    const auto [row, column] = position(offset);
    if (visible(row)) {
        screen_.locate(row, column);
    } else {
        // Text scrolled above the viewport stays in the edit buffer.
        screen_.locate(screen_.view_top(), 1);
    }
}

void LineEditor::redraw(const std::size_t from, const std::size_t old_size) {
    // Growth adds one character at the end. Let PRINT do any wrapping and
    // scrolling, then repaint the changed suffix at its shifted position.
    if (text_.size() > old_size) {
        const auto [row, column] = position(old_size);
        if (visible(row)) {
            screen_.locate(row, column);
            screen_.print_text(std::string_view(text_).substr(old_size));
            origin_row_ += screen_.csrlin() - position(text_.size()).row;
        }
    }
    for (std::size_t i = from; i < std::max(old_size, text_.size()); ++i) {
        const auto [row, column] = position(i);
        if (visible(row)) {
            const auto character =
                static_cast<std::uint8_t>(i < text_.size() ? text_[i] : ' ');
            screen_.put(row, column, Cell{character, screen_.attribute()});
        }
    }
    move_to(cursor_);
}

void LineEditor::type(const char character) {
    const std::size_t old_size = text_.size();
    const std::size_t from = cursor_;
    if (!insert_ && cursor_ < old_size) {
        text_[cursor_] = character;
    } else if (old_size < kLimit) {
        text_.insert(cursor_, 1U, character);
    } else {
        return;
    }
    ++cursor_;
    redraw(from, old_size);
}

void LineEditor::erase(const std::size_t from, const std::size_t count) {
    const std::size_t old_size = text_.size();
    text_.erase(from, count);
    cursor_ = from;
    redraw(from, old_size);
}

std::optional<std::vector<InputField>> split_input(
    const std::string_view line) {
    std::vector<InputField> fields;
    std::size_t at = 0;
    const auto skip_blanks = [&] {
        while (at < line.size() && line[at] == ' ') {
            ++at;
        }
    };
    while (true) {
        skip_blanks();
        InputField field;
        if (at < line.size() && line[at] == '"') {
            field.quoted = true;
            const auto close = line.find('"', at + 1U);
            const auto end =
                close == std::string_view::npos ? line.size() : close;
            field.text = std::string(line.substr(at + 1U, end - at - 1U));
            at = close == std::string_view::npos ? line.size() : close + 1U;
            skip_blanks();
            if (at < line.size() && line[at] != ',') {
                return std::nullopt;
            }
        } else {
            const auto comma = line.find(',', at);
            const auto end =
                comma == std::string_view::npos ? line.size() : comma;
            auto text = line.substr(at, end - at);
            while (!text.empty() && text.back() == ' ') {
                text.remove_suffix(1U);
            }
            field.text = std::string(text);
            at = end;
        }
        fields.push_back(std::move(field));
        if (at >= line.size()) {
            return fields;
        }
        ++at;  // the comma
    }
}

namespace {

bool is_digit_of(const char c, const int base) {
    if (c >= '0' && c <= '9') {
        return c - '0' < base;
    }
    if (base == 16) {
        return (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F');
    }
    return false;
}

int digit_value(const char c) {
    if (c >= '0' && c <= '9') {
        return c - '0';
    }
    return (c | 0x20) - 'a' + 10;
}

}  // namespace

std::optional<double> parse_input_number(std::string_view field) {
    while (!field.empty() && field.front() == ' ') {
        field.remove_prefix(1U);
    }
    while (!field.empty() && field.back() == ' ') {
        field.remove_suffix(1U);
    }
    if (field.empty()) {
        return 0.0;
    }
    std::size_t at = 0;
    bool negative = false;
    if (field[at] == '+' || field[at] == '-') {
        negative = field[at] == '-';
        ++at;
    }
    double value = 0.0;
    if (at < field.size() && field[at] == '&') {
        ++at;
        int base = 8;
        if (at < field.size() && (field[at] == 'h' || field[at] == 'H')) {
            base = 16;
            ++at;
        } else if (at < field.size() &&
                   (field[at] == 'o' || field[at] == 'O')) {
            ++at;
        }
        const auto first = at;
        while (at < field.size() && is_digit_of(field[at], base)) {
            value = value * base + digit_value(field[at]);
            ++at;
        }
        if (at == first) {
            return std::nullopt;
        }
    } else {
        std::string spelling;
        std::size_t digits = 0;
        while (at < field.size() && field[at] >= '0' && field[at] <= '9') {
            spelling.push_back(field[at++]);
            ++digits;
        }
        if (at < field.size() && field[at] == '.') {
            spelling.push_back(field[at++]);
            while (at < field.size() && field[at] >= '0' && field[at] <= '9') {
                spelling.push_back(field[at++]);
                ++digits;
            }
        }
        if (digits == 0) {
            return std::nullopt;
        }
        if (at < field.size() && (field[at] == 'e' || field[at] == 'E' ||
                                  field[at] == 'd' || field[at] == 'D')) {
            std::string exponent = "e";
            std::size_t next = at + 1U;
            if (next < field.size() &&
                (field[next] == '+' || field[next] == '-')) {
                exponent.push_back(field[next++]);
            }
            std::size_t exponent_digits = 0;
            while (next < field.size() && field[next] >= '0' &&
                   field[next] <= '9') {
                exponent.push_back(field[next++]);
                ++exponent_digits;
            }
            if (exponent_digits == 0) {
                return std::nullopt;
            }
            spelling += exponent;
            at = next;
        }
        value = std::strtod(spelling.c_str(), nullptr);
    }
    if (at < field.size() && (field[at] == '!' || field[at] == '#' ||
                              field[at] == '%' || field[at] == '&')) {
        ++at;
    }
    if (at != field.size() || !std::isfinite(value)) {
        return std::nullopt;
    }
    return negative ? -value : value;
}

}  // namespace wfc::brun71
