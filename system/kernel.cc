#include <tehmain>
#include <tehio>
#include <terminal.hh>
#include <tehsound.hh>

extern "C" {
    int __cxa_guard_acquire(long long* g) { return !*g; }
    void __cxa_guard_release(long long* g) { *g = 1; }
}

constexpr teh::sound play[8] = {
    { 330, 250 },
    { 294, 250 },
    { 392, 250 },
    { 349, 250 },
    { 494, 250 },
    { 440, 250 },
    { 523, 250 },
    { 494, 250 }
};

void loading_screen() {
    teh::clear();
    teh::settheme({teh::color::red, teh::color::black});
    teh::set_cursor(35, 7);
    teh::print("\xb1\xb1      \xb1\xb1");
    teh::set_cursor(35, 8);
    teh::print("\xb1\xb1      \xb1\xb1");
    teh::set_cursor(35, 9);
    teh::print("\xb1\xb1      \xb1\xb1");
    teh::set_cursor(35, 10);
    teh::print("\xb1\xb1      \xb1\xb1");
    teh::set_cursor(35, 11);
    teh::print("\xb1\xb1\xb1\xb1\xb1\xb1\xb1\xb1\xb1\xb1");
    teh::set_cursor(35, 12);
    teh::print("\xb1\xb1\xb1\xb1\xb1\xb1\xb1\xb1\xb1\xb1");
    teh::set_cursor(35, 13);
    teh::print("  \xb1\xb1\xb1\xb1\xb1\xb1  ");
    teh::set_cursor(35, 14);
    teh::print("  \xb1\xb1\xb1\xb1\xb1\xb1  ");
    teh::set_cursor(35, 15);
    teh::print("    \xb1\xb1    ");
    teh::set_cursor(35, 16);
    teh::print("    \xb1\xb1    ");
    for (int i = 0; i < 8; i++) {
        teh::playsound(play[i]);
    }
    teh::clear();
    teh::settheme({teh::color::white, teh::color::black});
    teh::set_cursor(46, 18);
    teh::print(']');
    teh::set_cursor(34, 18);
    teh::print('[');

    for(uint8 i = 0; i <= 10; i++) {
        teh::wait(100);
        teh::print((char)0xDB);
    }
}

void kernel_init() {
    timer_init();
    teh::screen_init();
    loading_screen();
    teh::settheme({teh::color::yellow, teh::color::black});
    /*if(teh::fs::init()) {
        teh::print("TEHFS inicializálva!\n", teh::color::light_green);
    } else {
        teh::print("TEHFS inicializálása sikertelen!\n", teh::color::red);
    }*/
}

extern "C" void main(void) {
    teh::clear();
    kernel_init();
    /*char txt[128];
    system("cls");
    teh::playsound(961, 40);
    while (1) {
        teh::print(">", {teh::color::white, teh::color::black});
        teh::input(txt);
        teh::endl();
        system(txt);
    }*/
   teh::tshell::run();
   while(1) {
    asm volatile("hlt");
   }
}
