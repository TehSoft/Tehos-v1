#include "terminal.hh"

namespace teh::tshell {
    char buffer[128];
#pragma region actions
    enum class func {
        na,
        //meta,
        esc,
        enter,
        backspace
    };
    struct action {
        bool ischar;
        union {
            func f;
            char c;
        };
    };
    action readaction() {
        char c = karakter_olvas();
        /*if (c == 0xE05B || c == 0xE05C)
            return { false, .f = func::meta };*/
        if (c == 0x01)
            return { false, .f = func::esc };
        char good = scancode_to_ascii(c);
        if (good == '\n')
            return { false, .f = func::enter };
        elif(good == '\b')
            return { false, .f = func::backspace };
        elif(good == '\0')
            return { false, .f = func::na };
        else
            return { true, .c = good };
        return { false, .f = func::na };
    }
#pragma endregion //actions
    void esc(uint8 pos) {
        teh::set_cursor(0, 0);
        for (int i = 0; i < 3; ++i)
            teh::char_fill(' ', { color::white, color::red });
        teh::set_cursor(0, 0);
        print("TehOS leallitasa?\nENTER: igen\nESC: nem", { color::white, color::red });
        while (true) {
            action act = readaction();
            if (act.ischar)
                continue;
            switch (act.f) {
            case func::enter:
                teh::clear(color::red);
                while (1) {
                    asm volatile("cli");
                    asm volatile("hlt");
                }

            case func::esc:
                teh::set_cursor(0, 0);
                teh::print('\xC9', { teh::color::light_cyan, teh::color::current });
                teh::char_fill('\xCD', { teh::color::light_cyan, teh::color::current });
                teh::print("\b\xBB\xBA", { teh::color::light_cyan, teh::color::current });
                teh::print("\x01                         TEHOS operacios rendszer                           \x01", { teh::color::light_green, teh::color::current });
                teh::print("\xBA\xC8", { teh::color::light_cyan, teh::color::current });
                teh::char_fill('\xCD', { teh::color::light_cyan, teh::color::current });
                teh::print("\b\xBC", { teh::color::light_cyan, teh::color::current });
                return;
                break;
            }
        }
        for (int i = 6; i < 24; ++i) {
            if (teh::get_from_screen(0, i) == ' ') {
                set_cursor(pos, i);
                break;
            }
        }
    }
    void run() {
        system("cls");
        uint8 pos = 0;
        set_cursor(0, 3);
        teh::print(">", { teh::color::white, teh::color::black });
        set_scroll_region(3, 23);
        while (1) {
            action act = readaction();
            if (act.ischar) {
                if (pos < sizeof(buffer) - 1) {
                    buffer[pos++] = act.c;
                    print(act.c, { color::yellow, color::black });
                }
                continue;
            }

            switch (act.f) {
            case func::enter:
                buffer[pos] = 0;
                teh::cout << '\n';
                system(buffer);
                teh::print(">", { teh::color::white, teh::color::black });
                pos = 0;
                break;

            case func::backspace:
                if (pos) {
                    buffer[pos] = 0;
                    --pos;
                    teh::backspace();
                }
                break;

            case func::esc:
                esc(pos);
                print('>', { color::white, color::black });
                break;

            default:
                break;
            }
        }
    }
}
