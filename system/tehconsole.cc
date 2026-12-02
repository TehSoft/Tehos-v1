#include "terminal.hh"

namespace teh {
    command parancsok[] = {
        { "help", teh::console::help, "Segitseg a parancsokhoz" },
        { "testchars", teh::console::testchars, "Temp!" },
        { "runapp", teh::console::openapp, "Alk. megnyitasa" },
        { "echo", teh::console::echo, "Szoveg kiirasa" },
        { "cls", teh::console::cls, "A kepernyo torlese" },
        //{ "tehlang", teh::console::tehlang, "A TEHLANG nyelv futtatasa" },
        { "exit", teh::console::exit, "A rendszer leallitasa" }
    };

    namespace console {
        void cmd(char* parancs) {
            parancs = trim_string(parancs);
            if (*parancs == '\0') {
                return;
            }
            for (command f : teh::parancsok) {
                if (strcmp(parancs, f.call, false)) {
                    f.func(trim_string(parancs + strlen(f.call)));
                    return;
                }
            }
            teh::print("Ismeretlen parancs:", {teh::color::light_red, teh::color::current});
            teh::print(parancs, {teh::color::red, teh::color::current});
            teh::endl();
            return;
        }
        void help(char* parancs) {
            if (*parancs == '\0') {
                for (command f : parancsok) {
                    teh::print(f.call, {teh::color::light_green, teh::color::current});
                    teh::print(" - ", {teh::color::light_green, teh::color::current});
                    teh::print(f.help, {teh::color::light_green, teh::color::current});
                    teh::endl();
                }
            }
            else {
                bool found = false;
                for (command f : parancsok) {
                    if (strcmp(parancs, f.call)) {
                        teh::print(f.help, {teh::color::light_green, teh::color::current});
                        teh::endl();
                        found = true;
                    }
                }
            }
        }

        void testchars(char* parancs) {
            for (int i = 0; i < 256; i++) {
                teh::print((int64)i);
                teh::print(": ");
                teh::print((char)i);
            }
        }

        void openapp(char* parancs) {
            if (*parancs == '\0') {
                return;
            }
            bool _ = teh::apps::useapp(parancs);
            system("cls");
            if (_) {
                teh::print("Alkalmazas sikeresen lefutott.\n", {teh::color::light_green, teh::color::current});
            }
            else {
                teh::print("Alkalmazas futtatasa sikertelen.\n", {teh::color::light_red, teh::color::current});
            }
        }

        void echo(char* parancs) {
            if (*parancs == '\0') {
                return;
            }
            teh::print(parancs, {teh::color::light_green, teh::color::current});
            teh::endl();
        }

        void cls(char* parancs) {
            if (*parancs != '\0') return;
            teh::clear();
            teh::print('\xC9', {teh::color::light_cyan, teh::color::current});
            teh::char_fill('\xCD', {teh::color::light_cyan, teh::color::current});
            teh::print("\b\xBB\xBA", {teh::color::light_cyan, teh::color::current});
            teh::print("\x01                         TEHOS operacios rendszer                           \x01", {teh::color::light_green, teh::color::current});
            teh::print("\xBA\xC8", {teh::color::light_cyan, teh::color::current});
            teh::char_fill('\xCD', {teh::color::light_cyan, teh::color::current});
            teh::print("\b\xBC", {teh::color::light_cyan, teh::color::current});
            teh::set_cursor(0, 24);
            teh::print("     ", {teh::color::white, teh::color::green});
            char_fill('\xDB', {color::blue, color::black});
            teh::set_cursor(0, 5);
        }

        /*void tehlang(char* parancs) {
            if (*parancs != '\0') return;
            teh::print("A TEHLANG nyelv futtatasa, exit a kilepeshez.\n", {teh::color::light_green, teh::color::current});
            char buffer[128];
            while (1) {
                teh::print(">>> ", {teh::color::light_green, teh::color::current});
                teh::input(buffer);
                if (strcmp(buffer, "exit")) {
                    teh::endl();
                    break;
                }
                teh::endl();
                buffer[127] = '\0';
                teh::lang::inline_tehlang(buffer);
                teh::endl();
            }
        }*/

        void exit(char* parancs) {
            if (*parancs != '\0') return;
            teh::tshell::esc();
        }
    };
};
void system(char* parancs) {
    parancs = trim_string(parancs);
    char* line_start = parancs;
    for (int i = 0; parancs[i] != '\0'; i++) {
        if (parancs[i] == '\n' || parancs[i] == ';') {
            parancs[i] = '\0';
            teh::console::cmd(line_start);
            line_start = parancs + i + 1;
        }
    }
    if (*line_start != '\0') {
        teh::console::cmd(line_start);
    }
}