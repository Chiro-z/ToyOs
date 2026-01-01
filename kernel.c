/* kernel.c - v6.0 (Windows 95 UI Style - Chicago) */

typedef unsigned char uint8;
typedef signed char int8;
typedef unsigned short uint16;
typedef unsigned int uint32;

// --- PORTLAR ---
#define VGA_MISC_WRITE 0x3C2
#define VGA_CRTC_INDEX 0x3D4
#define VGA_CRTC_DATA  0x3D5
#define VGA_SEQ_INDEX  0x3C4
#define VGA_SEQ_DATA   0x3C5
#define VGA_GC_INDEX   0x3CE
#define VGA_GC_DATA    0x3CF
#define VGA_AC_INDEX   0x3C0
#define VGA_AC_WRITE   0x3C0
#define VGA_AC_READ    0x3C1
#define VGA_INSTAT_READ 0x3DA
#define PS2_DATA_PORT   0x60
#define PS2_STATUS_PORT 0x64

#define SCREEN_WIDTH 320
#define SCREEN_HEIGHT 200

// --- RENK PALETİ (Win95 Yaklaşımı) ---
#define COL_BLACK 0
#define COL_WHITE 15
#define COL_GREY  7    // Ana gri
#define COL_DARK  8    // Gölge (Koyu Gri)
#define COL_TEAL  3    // Masaüstü (Cam göbeği)
#define COL_NAVY  1    // Başlık (Lacivert)
#define COL_RED   4    // Hata / Kapat

uint8* vga_memory = (uint8*)0xA0000;
uint8 back_buffer[SCREEN_WIDTH * SCREEN_HEIGHT];

// --- FONT (8x8) - Biraz daha okunaklı ---
const uint8 font8x8_basic[43][8] = {
    {0,0,0,0,0,0,0,0}, {0x18,0x3C,0x66,0x66,0x7E,0x66,0x66,0}, // A
    {0x7C,0x66,0x66,0x7C,0x66,0x66,0x7C,0}, // B
    {0x3C,0x66,0x60,0x60,0x60,0x66,0x3C,0}, // C
    {0x78,0x6C,0x66,0x66,0x66,0x6C,0x78,0}, // D
    {0x7E,0x60,0x60,0x78,0x60,0x60,0x7E,0}, // E
    {0x7E,0x60,0x60,0x78,0x60,0x60,0x60,0}, // F
    {0x3C,0x66,0x60,0x6E,0x66,0x66,0x3C,0}, // G
    {0x66,0x66,0x66,0x7E,0x66,0x66,0x66,0}, // H
    {0x3C,0x18,0x18,0x18,0x18,0x18,0x3C,0}, // I
    {0x06,0x06,0x06,0x06,0x06,0x66,0x3C,0}, // J
    {0xC6,0xCC,0xD8,0xF0,0xD8,0xCC,0xC6,0}, // K
    {0x60,0x60,0x60,0x60,0x60,0x60,0x7E,0}, // L
    {0xC6,0xEE,0xFE,0xD6,0xC6,0xC6,0xC6,0}, // M
    {0xC6,0xE6,0xF6,0xDE,0xCE,0xC6,0xC6,0}, // N
    {0x3C,0x66,0x66,0x66,0x66,0x66,0x3C,0}, // O
    {0x7C,0x66,0x66,0x7C,0x60,0x60,0x60,0}, // P
    {0x3C,0x66,0x66,0x66,0x6C,0x36,0x1C,0}, // Q
    {0x7C,0x66,0x66,0x7C,0x6C,0x66,0x63,0}, // R
    {0x3C,0x66,0x60,0x3C,0x06,0x66,0x3C,0}, // S
    {0x7E,0x18,0x18,0x18,0x18,0x18,0x18,0}, // T
    {0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0}, // U
    {0x66,0x66,0x66,0x66,0x66,0x3C,0x18,0}, // V
    {0xC6,0xC6,0xC6,0xD6,0xFE,0xEE,0xC6,0}, // W
    {0xC3,0x66,0x3C,0x18,0x3C,0x66,0xC3,0}, // X
    {0xC3,0x66,0x3C,0x18,0x18,0x18,0x18,0}, // Y
    {0x7E,0x06,0x0C,0x18,0x30,0x60,0x7E,0}, // Z
    {0x3C,0x66,0x6E,0x76,0x66,0x66,0x3C,0}, // 0
    {0x18,0x18,0x38,0x18,0x18,0x18,0x7E,0}, // 1
    {0x3C,0x66,0x06,0x0C,0x30,0x60,0x7E,0}, // 2
    {0x3C,0x66,0x06,0x1C,0x06,0x66,0x3C,0}, // 3
    {0x0C,0x1C,0x3C,0x6C,0x7E,0x0C,0x0C,0}, // 4
    {0x7E,0x60,0x7C,0x06,0x06,0x66,0x3C,0}, // 5
    {0x3C,0x60,0x60,0x7C,0x66,0x66,0x3C,0}, // 6
    {0x7E,0x06,0x0C,0x18,0x30,0x30,0x30,0}, // 7
    {0x3C,0x66,0x66,0x3C,0x66,0x66,0x3C,0}, // 8
    {0x3C,0x66,0x66,0x3E,0x06,0x06,0x3C,0}, // 9
    {0,0,0,0,0,0,0,0}, {0,0,0.18,0,0,0,0,0}, {0,0,0,0x7E,0,0,0,0},
    {0,0x66,0x3C,0xFF,0x3C,0x66,0,0}, {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0}, {0,0,0,0,0,0,0,0}
};

// --- PENCERE YAPISI ---
typedef struct {
    int x, y, w, h;
    int dragging;
    int active;
    int minimized;
    char title[20];
} Window;

Window myPC = { 40, 30, 140, 90, 0, 1, 0, "Bilgisayarim" };
Window notepad = { 100, 70, 150, 80, 0, 1, 0, "Not Defteri" };

// BAŞLAT MENÜSÜ DURUMU
int start_menu_open = 0;

// MOUSE
int mouse_x = 160, mouse_y = 100;
uint8 mouse_cycle = 0;
int8 mouse_packet[3];
int mouse_left_btn = 0;
int mouse_clicked_prev = 0; // Tıklama kontrolü (Debounce için)

// --- DONANIM IO ---
static inline void outb(uint16 port, uint8 val) { asm volatile ( "outb %0, %1" : : "a"(val), "Nd"(port) ); }
static inline uint8 inb(uint16 port) { uint8 ret; asm volatile ( "inb %1, %0" : "=a"(ret) : "Nd"(port) ); return ret; }

// --- VGA INIT (Standart) ---
unsigned char g_320x200x256[] = { 
/* MISC */ 0x63, /* SEQ */ 0x03, 0x01, 0x0F, 0x00, 0x0E,
/* CRTC */ 0x5F, 0x4F, 0x50, 0x82, 0x54, 0x80, 0xBF, 0x1F, 0x00, 0x41, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9C, 0x0E, 0x8F, 0x28, 0x40, 0x96, 0xB9, 0xA3, 0xFF,
/* GC */ 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x05, 0x0F, 0xFF,
/* AC */ 0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x41, 0x00, 0x0F, 0x00, 0x00
};
void vga_set_mode_13h() {
    int i; unsigned char *regs = g_320x200x256;
    outb(VGA_MISC_WRITE, *regs); regs++;
    for(i=0;i<5;i++){outb(VGA_SEQ_INDEX,i);outb(VGA_SEQ_DATA,*regs);regs++;}
    outb(VGA_CRTC_INDEX,0x03);outb(VGA_CRTC_DATA,inb(VGA_CRTC_DATA)|0x80);
    outb(VGA_CRTC_INDEX,0x11);outb(VGA_CRTC_DATA,inb(VGA_CRTC_DATA)&~0x80);
    regs[0x03]|=0x80;regs[0x11]&=~0x80;
    for(i=0;i<25;i++){outb(VGA_CRTC_INDEX,i);outb(VGA_CRTC_DATA,*regs);regs++;}
    for(i=0;i<9;i++){outb(VGA_GC_INDEX,i);outb(VGA_GC_DATA,*regs);regs++;}
    for(i=0;i<21;i++){inb(VGA_INSTAT_READ);outb(VGA_AC_INDEX,i);outb(VGA_AC_WRITE,*regs);regs++;}
    inb(VGA_INSTAT_READ);outb(VGA_AC_INDEX,0x20);
}

// --- MOUSE & BUFFERS ---
void mouse_wait(uint8 t){uint32 o=100000;if(t==0){while(o--)if((inb(0x64)&1)==1)return;}else{while(o--)if((inb(0x64)&2)==0)return;}}
void mouse_write(uint8 w){mouse_wait(1);outb(0x64,0xD4);mouse_wait(1);outb(0x60,w);}
uint8 mouse_read(){mouse_wait(0);return inb(0x60);}
void mouse_init(){uint8 s;mouse_wait(1);outb(0x64,0xA8);mouse_wait(1);outb(0x64,0x20);mouse_wait(0);s=(inb(0x60)|2);mouse_wait(1);outb(0x64,0x60);mouse_wait(1);outb(0x60,s);mouse_write(0xF6);mouse_read();mouse_write(0xF4);mouse_read();}

void put_pixel_buf(int x, int y, uint8 c){if(x<0||x>=320||y<0||y>=200)return;back_buffer[(y*320)+x]=c;}
void draw_rect_fill(int x, int y, int w, int h, uint8 c){for(int j=y;j<y+h;j++)for(int i=x;i<x+w;i++)put_pixel_buf(i,j,c);}
void swap_buffer(){for(int i=0;i<320*200;i++)vga_memory[i]=back_buffer[i];}

// --- CHICAGO UI PRIMITIVES (Win95'in Sırrı Burası!) ---

// 3D Kutu Çizer (Kabarık veya Basık)
// raised=1: Buton gibi dışa çıkık, raised=0: Yazı kutusu gibi içe göçük
void draw_3d_box(int x, int y, int w, int h, int raised) {
    uint8 c_topleft = raised ? COL_WHITE : COL_DARK; // Işık sol üstten gelir
    uint8 c_botright = raised ? COL_BLACK : COL_WHITE;
    
    draw_rect_fill(x, y, w, h, COL_GREY); // Ana gri zemin
    
    // Üst ve Sol Kenar
    draw_rect_fill(x, y, w, 1, c_topleft);
    draw_rect_fill(x, y, 1, h, c_topleft);
    
    // Alt ve Sağ Kenar
    draw_rect_fill(x, y+h-1, w, 1, c_botright);
    draw_rect_fill(x+w-1, y, 1, h, c_botright);
    
    // Win95 detayı: Çift kenar (Gölgeyi yumuşatır)
    uint8 c_shade = COL_DARK; // Ara gri
    if(raised) {
        draw_rect_fill(x+1, y+h-2, w-2, 1, c_shade);
        draw_rect_fill(x+w-2, y+1, 1, h-2, c_shade);
    }
}

// Bitmap Font Çizer
void draw_char(int x, int y, char c, uint8 color) {
    int idx = 0;
    if(c>='A'&&c<='Z') idx=c-'A'+1;
    else if(c>='a'&&c<='z') idx=c-'a'+1;
    else if(c>='0'&&c<='9') idx=c-'0'+27;
    else if(c==':') idx=38; else idx=39;
    
    for(int r=0;r<8;r++){
        uint8 row=font8x8_basic[idx][r];
        for(int cl=0;cl<8;cl++) if((row>>(7-cl))&1) put_pixel_buf(x+cl,y+r,color);
    }
}
void draw_text(int x, int y, char* s, uint8 c){int i=0;while(s[i]){draw_char(x+i*8,y,s[i],c);i++;}}

// --- WIDGET'LAR ---

void draw_button(int x, int y, int w, int h, char* label, int pressed) {
    draw_3d_box(x, y, w, h, !pressed);
    int txt_x = x + 4 + (pressed ? 1 : 0); // Basılınca yazı kayar
    int txt_y = y + 4 + (pressed ? 1 : 0);
    draw_text(txt_x, txt_y, label, COL_BLACK);
}

void draw_window_95(Window* win) {
    if(!win->active) return;
    
    // Pencere çerçevesi (3D Dışa çıkık)
    draw_3d_box(win->x, win->y, win->w, win->h, 1);
    
    // Başlık Çubuğu (Lacivert gradyan simülasyonu - Düz lacivert yapıyoruz)
    draw_rect_fill(win->x+3, win->y+3, win->w-6, 14, COL_NAVY);
    
    // Başlık Yazısı (Beyaz, Bold)
    draw_text(win->x+6, win->y+6, win->title, COL_WHITE);
    
    // Kapatma Butonu [X]
    int btn_x = win->x + win->w - 16;
    int btn_y = win->y + 5;
    draw_3d_box(btn_x, btn_y, 11, 10, 1);
    draw_char(btn_x+2, btn_y+1, 'X', COL_BLACK);
    
    // Menü Çubuğu (Dosya Duzen Gorunum) - Süs
    draw_text(win->x+6, win->y+20, "Dosya  Duzen", COL_BLACK);
    
    // İçerik Alanı (Beyaz, İçe göçük)
    draw_3d_box(win->x+4, win->y+32, win->w-8, win->h-36, 0); // raised=0 (içe göçük)
    draw_rect_fill(win->x+5, win->y+33, win->w-10, win->h-38, COL_WHITE); // İçi beyaz
}

void draw_taskbar() {
    // Taskbar (Gri, Dışa çıkık)
    draw_3d_box(0, SCREEN_HEIGHT-20, SCREEN_WIDTH, 20, 1);
    
    // Başlat Butonu (Eğer menü açıksan basılı çiz)
    draw_button(2, SCREEN_HEIGHT-18, 50, 16, "Baslat", start_menu_open);
    
    // Saat (Süs) (Sağ altta, içe göçük)
    draw_3d_box(SCREEN_WIDTH-45, SCREEN_HEIGHT-16, 40, 12, 0);
    draw_text(SCREEN_WIDTH-40, SCREEN_HEIGHT-14, "12:00", COL_BLACK);
}

void draw_start_menu() {
    if(!start_menu_open) return;
    // Sol alttan yukarı çıkan menü
    int mh = 80, mw = 100;
    int mx = 2, my = SCREEN_HEIGHT - 20 - mh;
    
    draw_3d_box(mx, my, mw, mh, 1);
    
    // Yan şerit (Win95 yazısı olan yer - Koyu Gri)
    draw_rect_fill(mx+2, my+2, 15, mh-4, COL_DARK);
    
    // Menü elemanları
    draw_text(mx+22, my+10, "Programlar", COL_BLACK);
    draw_text(mx+22, my+30, "Ayarlar", COL_BLACK);
    draw_text(mx+22, my+50, "Bul", COL_BLACK);
    draw_text(mx+22, my+65, "Kapat...", COL_BLACK);
}

void draw_mouse() {
    // Klasik Siyah Ok, Beyaz Kenarlı
    int x=mouse_x, y=mouse_y;
    // (Basit çizim)
    uint8 c=COL_WHITE; uint8 b=COL_BLACK;
    put_pixel_buf(x,y,c);
    put_pixel_buf(x,y+1,c); put_pixel_buf(x+1,y+1,c);
    put_pixel_buf(x,y+2,c); put_pixel_buf(x+1,y+2,b); put_pixel_buf(x+2,y+2,c);
    put_pixel_buf(x,y+3,c); put_pixel_buf(x+1,y+3,b);
    put_pixel_buf(x,y+4,c);
}

// --- LOGIC ---
void update() {
    // Fare Tıklama Algılama (Click Event)
    int clicked = (mouse_left_btn && !mouse_clicked_prev);
    mouse_clicked_prev = mouse_left_btn;

    // Başlat Butonu Tıklaması
    if(clicked) {
        // x: 2-52, y: 182-198
        if(mouse_x >= 2 && mouse_x <= 52 && mouse_y >= SCREEN_HEIGHT-18) {
            start_menu_open = !start_menu_open;
        }
    }
    
    // Pencere Sürükleme (Basitleştirilmiş)
    Window* active_win = &myPC; // Sadece myPC'yi hareket ettirelim örnek olarak
    if(mouse_left_btn && !active_win->dragging) {
        if(mouse_x >= active_win->x && mouse_x <= active_win->x+active_win->w &&
           mouse_y >= active_win->y && mouse_y <= active_win->y+14) {
            active_win->dragging = 1;
        }
    }
    if(mouse_left_btn && active_win->dragging) {
        active_win->x = mouse_x - (active_win->w/2);
        active_win->y = mouse_y - 7;
    }
    if(!mouse_left_btn) active_win->dragging = 0;
}

void mouse_handler_loop() {
    if((inb(0x64)&1)==0)return;
    mouse_packet[mouse_cycle]=inb(0x60); mouse_cycle++;
    if(mouse_cycle==3){
        mouse_cycle=0; if((mouse_packet[0]&8)==0)return;
        mouse_left_btn=(mouse_packet[0]&1);
        mouse_x+=mouse_packet[1]; mouse_y-=mouse_packet[2];
        if(mouse_x<0)mouse_x=0; if(mouse_x>=320)mouse_x=319;
        if(mouse_y<0)mouse_y=0; if(mouse_y>=200)mouse_y=199;
        update();
    }
}

// --- MAIN ---
void kernel_main() {
    vga_set_mode_13h();
    mouse_init();

    while(1) {
        for(int i=0;i<10;i++) mouse_handler_loop();

        // 1. Masaüstü Arkaplanı (Teal)
        draw_rect_fill(0, 0, 320, 200, COL_TEAL);

        // 2. Pencereler
        draw_window_95(&myPC);
        draw_window_95(&notepad);

        // 3. Arayüz
        draw_taskbar();
        draw_start_menu();
        
        // 4. Mouse
        draw_mouse();

        swap_buffer();
        for(int k=0;k<10000;k++);
    }
}
