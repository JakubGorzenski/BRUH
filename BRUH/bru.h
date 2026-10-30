/*  Buffer Rendering Utility  */
#include "short_types.h"
//#include <stdint.h>


#ifndef BRUH_LIB
#define BRUH_LIB

//  macros
#define BRUH_MAIN(bruh) sint bruh_main(bruh, sint bruh_state) {switch(bruh_state) case 0:{
#define BRUH_YIELD do {return __LINE__; case __LINE__:} while(0)
#define BRUH_END default: return bruh_state < -1 ? 0 : -1;}}

#define BRUH_ON_CLOSE case -1

#define BRUH_ACKNOWLEDGE return 0
#define BRUH_CLOSE return -1

#define STATIC(type, name) static type name; name = (type)

#define GET_PIXEL(spr, x, y) ((spr).buffer[(x) + (y) * (spr).real_width])

#define v2di(x, y) (v2di){{(x), (y)}}
#define v2diV(op, a) (v2di){{op ((a).x), op ((a).y)}}
#define v2diVV(a, op, b) (v2di){{((a).x) op ((b).x), ((a).y) op ((b).y)}}
#define v2diVN(a, op, b) (v2di){{((a).x) op (b), ((a).y) op (b)}}

#define v2df(x, y) (v2df){{(x), (y)}}
#define v2dfV(op, a) (v2df){{op ((a).x), op ((a).y)}}
#define v2dfVV(a, op, b) (v2df){{((a).x) op (float)((b).x), ((a).y) op (float)((b).y)}}
#define v2dfVN(a, op, b) (v2df){{((a).x) op (float)(b), ((a).y) op (float)(b)}}

#define STR(a, ...) StrCatList(MemTemp, -1, (string[]){STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_1(__VA_ARGS__)), (string){0}})
#define STR_ANY(var) _Generic(var, char*: StrC, slong: StrInt, sint: StrInt, sshort: StrInt, schar: StrInt, double: StrFloat, float: StrFloat, v2di: StrV2di)(var)
#define INTERNAL_STRING_1(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_2(__VA_ARGS__))
#define INTERNAL_STRING_2(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_3(__VA_ARGS__))
#define INTERNAL_STRING_3(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_4(__VA_ARGS__))
#define INTERNAL_STRING_4(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_5(__VA_ARGS__))
#define INTERNAL_STRING_5(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_6(__VA_ARGS__))
#define INTERNAL_STRING_6(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_7(__VA_ARGS__))
#define INTERNAL_STRING_7(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_8(__VA_ARGS__))
#define INTERNAL_STRING_8(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_9(__VA_ARGS__))
#define INTERNAL_STRING_9(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_A(__VA_ARGS__))
#define INTERNAL_STRING_A(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_B(__VA_ARGS__))
#define INTERNAL_STRING_B(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_C(__VA_ARGS__))
#define INTERNAL_STRING_C(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_D(__VA_ARGS__))
#define INTERNAL_STRING_D(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_E(__VA_ARGS__))
#define INTERNAL_STRING_E(a, ...) STR_ANY(a) __VA_OPT__(, INTERNAL_STRING_F(__VA_ARGS__))
#define INTERNAL_STRING_F(a, ...) STR_ANY(a) __VA_OPT__(, StrC("< STRING_ERROR >"))

//#define ASSERT(cond, ...) if(cond) {} else debug_print(STRING(__FILE__, " ", __LINE__, " " #cond __VA_OPT__(, __VA_ARGS__))) exit(0)


//  data types
typedef void*(*alloc)(slong size);

typedef struct {
    uint raw;
} pixel;

typedef union {
    struct { sint x; sint y; };
    struct { sint w; sint h; };
    struct { sint width; sint height; };
    ulong all_bits;
} v2di;

typedef union {
    struct { float x; float y; };
    struct { float w; float h; };
    struct { float width; float height; };
    ulong all_bits;
} v2df;

typedef struct {
    char* buffer;
    sint  buffer_size;
    sint  length;
} string;


typedef struct {
    pixel* buffer;
    v2di   start;
    v2di   size;
    sint   real_width;
} sprite;

typedef struct {
    float* buffer;
    //  uint start;
    //  uint size;
    uint buffer_size;   //  real_size
    //  uint read_head;
} sound;

typedef struct {
    sint line_height;
    struct {
        sint width;
        sint start_y;
        ulong data;
    } letter['~' - ' ' + 1];
} font;


typedef struct {
    cstr  window_title;
    v2di  resolution;
    float scale;
    uint  fps_cap;
    bool  hide_cursor;
    bool  debug_color;
} bruh_set;

typedef struct {
    font* font;
    pixel color;
    uchar tab_width;
    bool  ignore_special;
} text_set;


typedef struct bruh {
    //  outputs
    sprite screen;
    sound audio;

    //  inputs
    uint delta_ms;
    sint in[128];
    v2di mouse;
    sint mouse_wheel;
} bruh;


enum input_key_values {
    KEY_Mod,                //  0   in[KEY_Mod] == KEY_Shift | KEY_Ctrl | KEY_Alt

    KEY_MouseLeft, KEY_MouseMiddle, KEY_MouseRight,
    //KEY_MouseBack,
    //KEY_MouseForward,     //  5

    KEY_Backspace = '\b',   //  8
    KEY_Tab = '\t',         //  9
    KEY_Enter = '\n',       //  10
    KEY_F1 = 11, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10, KEY_F11, KEY_F12,
    KEY_PrintScreen,        //  23
    KEY_ScrollLock,
    KEY_PauseBreak,
    KEY_CapsLock,
    KEY_Esc,
    KEY_Windows,            //  28

    KEY_Space = ' ',        //  32
    KEY_Insert,
    KEY_Home,
    KEY_PageUp,
    KEY_Delete,
    KEY_End,
    KEY_PageDown,
    KEY_NumLock,            //  39

    KEY_Shift = 0x29,       //  41  0b00101001
    KEY_Ctrl = 0x2a,        //  42  0b00101010
    KEY_Alt = 0x2c,         //  44  0b00101100
                            //  '-' 45 -> 'A' 65 -> 'Z' 90 -> ']' 93
                            //  '.' 46
                            //  '/' 47
                            //  '0' - '9' 48 - 57

                            //  ';' 59
    KEY_ArrowLeft = '<',    //  60
                            //  '=' 61
    KEY_ArrowRight = '>',   //  62
    KEY_Pressed = '?',      //  63 id of a pressed key

                            //  'A' - 'Z' 65 - 90
                            //  '[' 91
                            //  '\' 92
                            //  ']' 93
    KEY_ArrowUp = '^',      //  94
    KEY_NumDiv = 95,
    KEY_NumMul,
    KEY_NumSub,
    KEY_NumAdd,
    KEY_NumDel,             //  99
    KEY_Num0 = 100, KEY_Num1, KEY_Num2, KEY_Num3, KEY_Num4, KEY_Num5, KEY_Num6, KEY_Num7, KEY_Num8, KEY_Num9,
                            //  110

    KEY_ArrowDown = 'v',    //  118

    KEY_Text = '|',         //  124 typed in char
};



//  bruh_os.c
void bruh_settings(bruh* bruh, bruh_set settings);
//bruh_set bruh_available_settings();  //  implement somthing to allow for platform dependent bechavior



void* MemGet(slong size);
void  MemFree(void* memory);
void* MemTemp(slong size);


void file_load  (string* ret, alloc alloc, slong min_size, string file_name);
bool file_wait  (string* file);
void file_save  (string* save, string file_name);
void file_append(string* append, string file_name);
void file_delete(string file_name);


pixel Rgb3(uchar r, uchar g, uchar b);
uint  RgbFrom(pixel p);


double time_between_calls_ms(bool set_zero);
void   debug_print(string str);


//  bruh.c

//  returns:    0 if f is a number
//  1 if f == +inf
// -1 if f == -inf
//  2 if f == +nan
// -2 if f == -nan
sint MathFloatType(double f);
double MathInf(void);
double MathNan(void);

double MathSin(double x);
double MathCos(double x);
double MathTan(double x);

double MathSqrt(double x);


pixel Rgb(uint rgb);


string StrC(char* cstr);
string StrInt(slong n);
string StrFloat(double f);
string StrV2di(v2di p);

string StrNew(alloc alloc, int size);
string StrAppend(string* out, string append);
string StrCatList(alloc alloc, uint count, string* str);
string StrCut(string* str, sint pos);
string StrCutEnd(string* str, sint pos);
string StrSub(string str, sint start, sint length);

cstr StrToCstr(string str);

sint StrFind(string str, string look_for);
sint StrFindLast(string str, string look_for);
bool StrIsEqual(string a, string b);


slong IntMin(slong a, slong b);
slong IntMax(slong a, slong b);
slong IntClamp(slong min, slong val, slong max);
slong IntAbs(slong a);

double FloatMin(double a, double b);
double FloatMax(double a, double b);
double FloatClamp(double min, double val, double max);
double FloatAbs(double a);

v2di V2diMin(v2di a, v2di b);
v2di V2diMax(v2di a, v2di b);
v2di V2diClamp(v2di min, v2di val, v2di max);
bool V2diIsEqual(v2di a, v2di b);
bool V2diIsInside(v2di p, v2di pos, v2di size);


sprite SprNew(alloc alloc, v2di size);

sprite SprMove(sprite spr, v2di pos);
sprite SprSize(sprite spr, v2di size);
sprite SprWin(sprite spr, v2di pos, v2di size);

sprite SprCutL(sprite* spr, sint cut_by);
sprite SprCutR(sprite* spr, sint cut_by);
sprite SprCutT(sprite* spr, sint cut_by);
sprite SprCutB(sprite* spr, sint cut_by);


void draw_pixel(sprite out, v2di pos, pixel color);
void draw_fill(sprite out, pixel color);
void draw_spr(sprite out, sprite in);
void draw_circle(sprite out, sint d, pixel color);
void draw_line(sprite out, v2di a, v2di b, pixel color);
void draw_text(sprite out, v2di* cursor, string text, text_set* settings);



//  user entry point
sint bruh_main(bruh* bruh, sint state);

#endif
