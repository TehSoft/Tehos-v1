#include "tehio"

namespace teh {

    static constexpr int SCREEN_WIDTH = 80;
    static constexpr int SCREEN_HEIGHT = 25;

    static int scroll_top = 0;
    static int scroll_bottom = SCREEN_HEIGHT - 1;
    int x = 0;
    int y = 0;
    static uint32 pending_scrolls = 0;

    theme current_theme = { color::white, color::black };

    uint8 make_attribute(theme colors) {
        if (colors.foreground == color::current) {
            colors.foreground = current_theme.foreground;
        }
        if (colors.background == color::current) {
            colors.background = current_theme.background;
        }

        uint8 fg = static_cast<uint8>(colors.foreground) & 0x0F;
        uint8 bg = static_cast<uint8>(colors.background) & 0x0F;
        return static_cast<uint8>((bg << 4) | fg);
    }

    void cursor_refresh() {
        uint16 position = static_cast<uint16>(y * SCREEN_WIDTH + x);
        cpu::outb(0x3D4, 0x0F);
        cpu::outb(0x3D5, (uint8)(position & 0xFF));
        cpu::outb(0x3D4, 0x0E);
        cpu::outb(0x3D5, (uint8)((position >> 8) & 0xFF));
    }

    void set_cursor(int nx, int ny) {

        if (nx < 0 || nx >= SCREEN_WIDTH || ny < 0 || ny >= SCREEN_HEIGHT) {
            return;
        }
        x = nx;
        y = ny;
        pending_scrolls = 0;
        cursor_refresh();
    }

    void clear(color c) {
        uint8 attribute = make_attribute({ c, c });
        for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT * 2; i += 2) {
            video_memory[i] = ' ';
            video_memory[i + 1] = static_cast<char>(attribute);
        }
        x = 0;
        y = 0;
        pending_scrolls = 0;
        cursor_refresh();
    }

    static void scroll() {
        // Ha érvénytelen a régió, ne csináljon semmit
        // (top == bottom megengedett, ilyenkor csak törli az adott sort)
        if (scroll_top < 0 || scroll_bottom >= SCREEN_HEIGHT || scroll_top > scroll_bottom) {
            return;
        }

        const int row_bytes = SCREEN_WIDTH * 2;

        // 1. Sorok feljebb másolása (csak ha legalább 2 soros a régió)
        for (int row = scroll_top; row < scroll_bottom; ++row) {
            for (int column = 0; column < row_bytes; ++column) {
                video_memory[row * row_bytes + column] =
                    video_memory[(row + 1) * row_bytes + column];
            }
        }

        // 2. A legalsó sor (scroll_bottom) törlése szóközzel
        const uint8 attribute = make_attribute({ color::current, color::current });
        const int last_row_start = scroll_bottom * row_bytes;
        for (int column = 0; column < SCREEN_WIDTH; ++column) {
            const int index = last_row_start + column * 2;
            video_memory[index] = ' ';
            video_memory[index + 1] = static_cast<char>(attribute);
        }
    }



    static void apply_pending_scrolls() {
        while (pending_scrolls > 0) {
            scroll();
            --pending_scrolls;
        }
        x = 0;
        y = scroll_bottom;
    }

    void endl() {
        x = 0;
        if (y < scroll_bottom) {
            ++y;
        }
        else if (y == scroll_bottom && pending_scrolls < static_cast<uint32>(scroll_bottom - scroll_top + 1)) {

            ++pending_scrolls;
        }

        cursor_refresh();
    }

    void set_scroll_region(int top, int bottom) {
        if (top < 0 || bottom >= SCREEN_HEIGHT || top > bottom) {
            return;
        }
        scroll_top = top;
        scroll_bottom = bottom;
        pending_scrolls = 0;
        cursor_refresh();
    }

    void settheme(theme colors) {
        if (colors.foreground != color::current) {
            current_theme.foreground = static_cast<color>(static_cast<uint8>(colors.foreground) & 0x0F);
        }
        if (colors.background != color::current) {
            current_theme.background = static_cast<color>(static_cast<uint8>(colors.background) & 0x0F);
        }
        cursor_refresh();
    }

    void save_screen(screen_state& state) {
        for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT * 2; ++i) {
            state.video[i] = video_memory[i];
        }
        state.cursor_x = x;
        state.cursor_y = y;
        state.pending_scrolls = pending_scrolls;
        state.scroll_top = scroll_top;
        state.scroll_bottom = scroll_bottom;
        state.active_theme = current_theme;
    }

    void restore_screen(const screen_state& state) {
        for (int i = 0; i < SCREEN_WIDTH * SCREEN_HEIGHT * 2; ++i) {
            video_memory[i] = state.video[i];
        }
        x = state.cursor_x;
        y = state.cursor_y;
        pending_scrolls = state.pending_scrolls;
        scroll_top = state.scroll_top;
        scroll_bottom = state.scroll_bottom;
        current_theme = state.active_theme;
        cursor_refresh();
    }

    void backspace(bool move_cursor) {
        if (move_cursor) {

            if (pending_scrolls > 0) {
                --pending_scrolls;
                if (pending_scrolls > 0) {
                    cursor_refresh();
                    return;
                }
                x = SCREEN_WIDTH - 1;
                y = scroll_bottom;
            }
            elif(x > 0) {
                --x;
            }
            elif(y > 0) {
                --y;
                x = SCREEN_WIDTH - 1;
            }
            else {
                return;
            }
        }
        unsigned short position = static_cast<unsigned short>(y * SCREEN_WIDTH + x);
        video_memory[position * 2] = ' ';
        video_memory[position * 2 + 1] = static_cast<char>(make_attribute({ color::current, color::current }));
        cursor_refresh();
    }

    char get_from_screen(int x, int y) {
        return video_memory[y * SCREEN_WIDTH + x];
    }

    void print(char character, theme colors) {
        if (character == '\n') {
            endl();
            return;
        }
        elif(character == '\b') {
            backspace();
            return;
        }
        elif(character == '\t') {
            for (int i = 0; i < 4; i++) {
                print(' ', colors);
            }
            return;
        }

        if (pending_scrolls > 0) {
            apply_pending_scrolls();
        }

        int index = (y * SCREEN_WIDTH + x) * 2;
        video_memory[index] = character;
        video_memory[index + 1] = static_cast<char>(make_attribute(colors));

        if (x < SCREEN_WIDTH - 1) {
            ++x;
        }
        else {
            x = 0;
            if (y < scroll_bottom) {
                ++y;
            }
            else if (y == scroll_bottom && pending_scrolls < static_cast<uint32>(scroll_bottom - scroll_top + 1)) {
                ++pending_scrolls;
            }

        }
        cursor_refresh();
    }

    void print(const char* text, theme colors) {
        for (int i = 0; text[i] != '\0'; i++) {
            print(text[i], colors);
        }
    }

    void char_fill(char character, theme colors) {
        int remaining = SCREEN_WIDTH - x;
        for (int i = 0; i < remaining; ++i) {
            print(character, colors);
        }
    }

    void print(int64 number, theme colors) {
        if (number < 0) {
            number = -number;
            print('-', colors);
        }
        int length = 0;
        if (number == 0) {
            length = 1;
        }
        else {
            int64 temporary = number;
            while (temporary > 0) {
                temporary /= 10;
                length++;
            }
        }

        int digits[length];
        for (int i = 0; i < length; i++) {
            digits[i] = number % 10;
            number /= 10;
        }
        for (int i = length - 1; i >= 0; i--) {
            print(static_cast<char>('0' + digits[i]), colors);
        }
    }

    void screen_init() {
        (void)cpu::inb(0x3DA);
        cpu::outb(0x3C0, 0x10);
        uint8 mode_control = cpu::inb(0x3C1);

        (void)cpu::inb(0x3DA);
        cpu::outb(0x3C0, 0x30);
        cpu::outb(0x3C0, static_cast<uint8>(mode_control & ~0x08));

        (void)cpu::inb(0x3DA);
        cpu::outb(0x3D4, 0x0A);
        uint8 val_0A = cpu::inb(0x3D5);
        cpu::outb(0x3D5, (val_0A & 0xC0) | 13);

        cpu::outb(0x3D4, 0x0B);
        uint8 val_0B = cpu::inb(0x3D5);
        cpu::outb(0x3D5, (val_0B & 0xE0) | 15);
    }

};
