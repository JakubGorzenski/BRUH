/*  PLATFORM INDEPENDENT FUNCTIONS  */

static void internal_bruh_init();
#ifdef _WIN64
    #include "bruh_win.c"
#elif __wasm__
    #include "bruh_wasm.c"
#endif

#define v internal_bruh
static struct {
    double* sin_table;
    uint sin_table_last;
} v;


static void internal_bruh_generate_sin_table(uint i1, uint i2, double x1, double x2, double y1, double y2) {
    uint avg_idx = (i1 + i2) / 2;
    if(avg_idx == i1 || avg_idx == i2)
        return;
    
    double a = x1 - x2;
    double b = y1 - y2;
    a = a > 0 ? a : -a;
    b = b > 0 ? b : -b;

    double dist = MathSqrt(a * a + b * b);
    v.sin_table[avg_idx] = a / dist;

    internal_bruh_generate_sin_table(i1,     avg_idx,
                                    x1,     b / dist,
                                    y1,     a / dist);

    internal_bruh_generate_sin_table(avg_idx,    i2,
                                    b / dist,   x2,
                                    a / dist,   y2);
}
static void internal_bruh_init() {
    static const uint sin_prec = 10;

    v.sin_table_last = (1LL << sin_prec);
    v.sin_table = MemGet(sizeof(double) * (v.sin_table_last + 1));

    v.sin_table[0] = 0.0;
    v.sin_table[v.sin_table_last] = 1.0;
    internal_bruh_generate_sin_table(0,      v.sin_table_last,
                                    1.0,    0.0,
                                    0.0,    1.0);
}



sint MathFloatType(double f) {
    union {
        double f;
        ulong ll;
    } fll = {f};
    if((fll.ll & 0x7ff0'0000'0000'0000) == 0x7ff0'0000'0000'0000) {
        if(fll.ll & 0x000f'ffff'ffff'ffff) {
            if(fll.ll & 0x8000'0000'0000'0000)
                return -2;
            else
                return  2;
        } else {
            if(fll.ll & 0x8000'0000'0000'0000)
                return -1;
            else
                return  1;
        }
    }
    return 0;
}
double MathInf(void) {
    union {
        ulong ll;
        double f;
    } llf = {0x7ff0'0000'0000'0000};
    return llf.f;
}
double MathNan(void) {
    union {
        ulong ll;
        double f;
    } llf = {0x7ff8'0000'0000'0001};    //  qNaN
    return llf.f;
}

double MathSin(double x) {
    if(MathFloatType(x))
        return x;

    x = x > 0.0 ? x : 0.5 - x;
    ulong table_idx = x * 4.0 * v.sin_table_last;
    double remainder = x * 4.0 * v.sin_table_last - table_idx;

    sint lower_idx = table_idx % v.sin_table_last;
    sint lower_idx_quadrant = (ulong)(table_idx / v.sin_table_last) % 4;
    double lower_bound;
    switch(lower_idx_quadrant) {
    case 0: lower_bound =  v.sin_table[lower_idx];                    break;
    case 1: lower_bound =  v.sin_table[v.sin_table_last - lower_idx]; break;
    case 2: lower_bound = -v.sin_table[lower_idx];                    break;
    case 3: lower_bound = -v.sin_table[v.sin_table_last - lower_idx]; break;
    }
    
    table_idx += 1;
    sint upper_idx = table_idx % v.sin_table_last;
    sint upper_idx_quadrant = (ulong)(table_idx / v.sin_table_last) % 4;
    double upper_bound;
    switch(upper_idx_quadrant) {
    case 0: upper_bound =  v.sin_table[upper_idx];                    break;
    case 1: upper_bound =  v.sin_table[v.sin_table_last - upper_idx]; break;
    case 2: upper_bound = -v.sin_table[upper_idx];                    break;
    case 3: upper_bound = -v.sin_table[v.sin_table_last - upper_idx]; break;
    }

    return lower_bound * (1.0 - remainder) + upper_bound * (remainder);
}
double MathCos(double x) {
    return MathSin(0.25 - x);
}
double MathTan(double x) {
    return MathSin(x) / MathCos(x);
}

double MathSqrt(double x) {
    if(MathFloatType(x))
        return x;
    if(x < 0.0)
        return MathNan();

    double ret = x > 1.0 ? x : 1.0;
    for(double prec = ret * 0.5; prec > 1e-20; prec /= 2) {
        if(ret * ret > x)
            ret -= prec;
        else
            ret += prec;
    }
    return ret;
}


//  fix with spr_move/spr_size ? maybe ?
//  or remove bc useless?
/*sprite SprFlip(sprite spr) {   
    spr.buffer += spr.real_width * (spr.size.h - 1);
    spr.real_width = -spr.real_width;
    return spr;
}*/
pixel Rgb(uint rgb) {
    uchar r = rgb >> 16, g = rgb >> 8, b = rgb >> 0;
    return Rgb3(r, g, b);
}


string StrC(char* cstr) {
    string ret = {0};

    ret.buffer = cstr;
    while(*cstr++)
        ret.length++;

    return ret;
}
string StrInt(slong n) {
    sint length = 0;
    slong d = n;
    if(n < 0) {
        length++;
        d = -n;
    }
    do {
        length++;
        d /= 10;
    } while(d >= 1);

    string ret = StrNew(MemTemp, length);
    if(ret.buffer_size) {
        ret.length = length;
        if(n < 0) {
            ret.buffer[0] = '-';
            n = -n;
        }
        do {
            ret.buffer[--length] = '0' + n % 10;
            n /= 10;
        } while(n >= 1);
    }
    return ret;
}
string StrFloat(double f) {
    switch(MathFloatType(f)) {
    case  1: return StrC("+inf");
    case -1: return StrC("-inf");
    case  2: return StrC("+nan");
    case -2: return StrC("-nan");
    }

    sint length = 0;
    sint length_frac = 6;
    double d = f;
    if(f < 0) {
        length++;
        d = -f;
    }
    do {
        length++;
        d /= 10;
    } while(d >= 1);

    if(length >= 9)
        return STR(d * 10, "e", length - 1);

    string ret = StrNew(MemTemp, length + length_frac + sizeof(char));
    if(ret.buffer_size) {
        ret.length = length;
        d = f;
        d -= (sint)f;
        if(f < 0) {
            ret.buffer[0] = '-';
            f = -f;
            d = -d;
        }
        do {
            ret.buffer[--length] = '0' + (sint)f % 10;
            f /= 10;
        } while(f >= 1);
        ret.buffer[ret.length++] = '.';
        for(sint i = 0; i < length_frac; i++) {
            d *= 10;
            ret.buffer[ret.length++] = '0' + (sint)d % 10;
        }
    }
    return ret;
}
string StrV2di(v2di p) {
    return STR("v2di(", p.x, ", ", p.y, ")");
}

string StrNew(alloc alloc, sint size) {
    if(size <= 0)
        return StrC("");
    string ret = {0};
    ret.buffer = alloc(size + 1);   //  space for '\0'
    ret.buffer_size = size;
    if(ret.buffer) {
        ret.buffer[ret.buffer_size] = '\0';
        return ret;
    }
    return StrC("");
}
string StrAppend(string* out, string append) {
    sint size = IntMin(out->buffer_size - out->length, append.length);

    for(sint i = 0; i < size; i++)
        out->buffer[out->length + i] = append.buffer[i];
    out->length += size;

    return *out;
}
string StrCatList(alloc alloc, uint count, string* str) {
    uint size = 0;
    for(uint i = 0; i < count; i++)
        if(str[i].buffer)
            size += str[i].length;
        else {
            count = i - 1;
            break;
        }
    
    string ret = StrNew(alloc, size);
    for(uint i = 0; i < count; i++)
        StrAppend(&ret, str[i]);
    
    return ret;
}
string StrCut(string* str, sint pos) {
    string ret = StrSub(*str, 0, pos);
    *str = StrSub(*str, pos, str->length - pos);
    return ret;
}
string StrCutEnd(string* str, sint pos) {
    string out = *str;
    *str = StrCut(&out, pos);
    return out;
}
string StrSub(string str, sint start, sint length) {
    start  = IntMax(start,  0);
    length = IntMax(length, 0);

    str.buffer += start;
    str.buffer_size = 0;

    str.length = IntClamp(0, str.length - start, length);
    return str;
}

cstr StrToCstr(string str) {
    if(str.buffer[str.length] == '\0')
        return str.buffer;
    return StrCatList(MemTemp, 1, (string[]){str}).buffer;
}

sint StrFind(string str, string look_for) {
    for(sint i = 0; i < str.length; i++)
        for(sint j = 0; str.buffer[i + j] == look_for.buffer[j]; j++)
            if(look_for.length <= j + 1)
                return i;
    return str.length;
}
sint StrFindLast(string str, string look_for) {
    for(sint i = str.length - look_for.length; i >= 0; i--)
        for(sint j = 0; str.buffer[i + j] == look_for.buffer[j]; j++)
            if(look_for.length <= j + 1)
                return i;
    return 0;
}
bool StrIsEqual(string a, string b) {
    if(a.length != b.length)
        return false;
    
    for(sint i = 0; i < a.length; i++)
        if(a.buffer[i] != b.buffer[i])
            return false;
    
    return true;
}


slong IntMin(slong a, slong b) {
    return a < b ? a : b;
}
slong IntMax(slong a, slong b) {
    return a > b ? a : b;
}
slong IntClamp(slong min, slong val, slong max) {
    val = IntMin(val, max);
    val = IntMax(val, min);
    return val;
}
slong IntAbs(slong a) {
    return a < 0 ? -a : a;
}

double FloatMin(double a, double b) {
    return a < b ? a : b;
}
double FloatMax(double a, double b) {
    return a > b ? a : b;
}
double FloatClamp(double min, double val, double max) {
    val = FloatMin(val, max);
    val = FloatMax(val, min);
    return val;
}
double FloatAbs(double a) {
    return a < 0 ? -a : a;
}

v2di V2diMin(v2di a, v2di b) {
    a.x = a.x < b.x ? a.x : b.x;
    a.y = a.y < b.y ? a.y : b.y;
    return a;
}
v2di V2diMax(v2di a, v2di b) {
    a.x = a.x > b.x ? a.x : b.x;
    a.y = a.y > b.y ? a.y : b.y;
    return a;
}
v2di V2diClamp(v2di min, v2di val, v2di max) {
    val = V2diMin(val, max);
    val = V2diMax(val, min);
    return val;
}
bool V2diIsEqual(v2di a, v2di b) {
    return (a.x == b.x) && (a.y == b.y);
}
bool V2diIsInside(v2di p, v2di pos, v2di size) {
    p = v2diVV(p, -, pos);

    if(v2diVN(p, <, 0).all_bits || v2diVV(p, >=, size).all_bits)
        return false;
    else
        return true;
}


sprite SprNew(alloc alloc, v2di size) {
    sprite ret = {0};
    ret.buffer = alloc(size.w * size.h * sizeof(pixel));
    if(!ret.buffer)
        return (sprite){0};

    ret.size = size;
    ret.real_width = size.w;
    return ret;
}

sprite SprMove(sprite spr, v2di pos) {
    spr.size = v2diVV(spr.size, -, pos);
    spr.start = V2diMax(v2diVV(spr.start, -, pos), v2di(0, 0));
    spr.buffer += pos.x + pos.y * spr.real_width;
    return spr;
}
sprite SprSize(sprite spr, v2di size) {
    spr.size = V2diMin(spr.size, size);
    return spr;
}
sprite SprWin(sprite spr, v2di pos, v2di size) {
    spr = SprMove(spr, pos);
    spr = SprSize(spr, size);
    return spr;
}

sprite SprCutL(sprite* spr, sint cut_by) {
    if(cut_by < 0)
        return (sprite){0};
    sprite out = SprSize(*spr, v2di(cut_by, spr->size.h));
    *spr = SprMove(*spr, v2di(cut_by, 0));
    return out;
}
sprite SprCutR(sprite* spr, sint cut_by) {
    sprite out = *spr;
    *spr = SprCutL(&out, spr->size.w - cut_by);
    return out;
}
sprite SprCutT(sprite* spr, sint cut_by) {
    if(cut_by < 0)
        return (sprite){0};
    sprite out = SprSize(*spr, v2di(spr->size.w, cut_by));
    *spr = SprMove(*spr, v2di(0, cut_by));
    return out;
}
sprite SprCutB(sprite* spr, sint cut_by) {
    sprite out = *spr;
    *spr = SprCutT(&out, spr->size.h - cut_by);
    return out;
}


void draw_pixel(sprite out, v2di pos, pixel color) {
    if(V2diIsInside(pos, out.start, out.size)) {
        GET_PIXEL(out, pos.x, pos.y) = color;
    }
}
void draw_fill(sprite out, pixel color) {
    for(sint y = out.start.y; y < out.size.h; y++)
    for(sint x = out.start.x; x < out.size.w; x++) {
        GET_PIXEL(out, x, y) = color;
    }
}
void draw_spr(sprite out, sprite in) {
    v2di size = V2diMin(in.size, out.size);
    v2di start = V2diMax(in.start, out.start);

    for(sint y = start.y; y < size.h; y++)
    for(sint x = start.x; x < size.w; x++) {
        GET_PIXEL(out, x, y) = GET_PIXEL(in, x, y);
    }
}
void draw_circle(sprite out, sint d, pixel color) {
    sint r = d/2;
    sint even = !(d&1);

    v2di start = v2diVN(out.start, -, r);
    v2di size  = V2diMin(out.size, v2di(d, d));
    size  = v2diVN(size, -, r);

    sint r2 = (d*d)/4;

    for(sint y = start.y; y < size.y; y++)
    for(sint x = start.x; x < size.x; x++) {
        if(x*x + y*y + even*(x+y) < r2) {
            GET_PIXEL(out, x + r, y + r) = color;
        }
    }
}
void draw_line(sprite out, v2di a, v2di b, pixel color) {
    v2di diff = v2diVV(b, -, a);
    sint d = IntMax(IntAbs(diff.x), IntAbs(diff.y));

    v2df pos = v2dfV(,a);
    v2df delta = v2dfVN(diff, /, d);

    for(sint i = 0; i <= d; i++) {
        draw_pixel(out, v2diVN(pos, +, 0.5), color);
        pos = v2dfVV(pos, +, delta);
    }
}
void draw_text(sprite out, v2di* cursor, string text, text_set* settings) {
    if(!cursor)
        cursor = &v2di(0, 0);

    if(!settings)
        settings = &(text_set){
            .color = Rgb(0xffffff),
            .tab_width = 4,
        };

    pixel color = settings->color;
    font* used_font = settings->font;
    if(!used_font) {
        used_font = &(font){
            .line_height = 8,
            .letter = {
                {1, 7, 0x0},
                {1, 5, 0x1d},
                {3, 2, 0x2d},
                {5, 5, 0xafabea},
                {3, 5, 0x2eba},
                {3, 5, 0x52a5},
                {5, 5, 0x8a364d},
                {1, 2, 0x3},
                {2, 7, 0x1aa9},
                {2, 7, 0x2556},
                {3, 3, 0x155},
                {3, 5, 0xba},
                {1, 6, 0x3},
                {2, 4, 0x3},
                {1, 5, 0x1},
                {3, 5, 0x12a4},
                {3, 5, 0x3b6e},
                {3, 5, 0x2c97},
                {3, 5, 0x62e7},
                {3, 5, 0x728e},
                {3, 5, 0x4979},
                {3, 5, 0x79ce},
                {3, 5, 0x39ee},
                {3, 5, 0x72a4},
                {3, 5, 0x3bee},
                {3, 5, 0x3bce},
                {1, 5, 0x9},
                {1, 6, 0x13},
                {2, 5, 0x19},
                {3, 5, 0x1c7},
                {2, 5, 0x26},
                {2, 5, 0x262},
                {4, 5, 0x69b87},
                {3, 5, 0x2bed},
                {3, 5, 0x6bae},
                {3, 5, 0x3923},
                {3, 5, 0x6b6e},
                {3, 5, 0x79a7},
                {3, 5, 0x79a4},
                {4, 5, 0x78b97},
                {3, 5, 0x5bed},
                {3, 5, 0x7497},
                {3, 5, 0x724e},
                {3, 5, 0x5bad},
                {3, 5, 0x4927},
                {5, 5, 0x11dd6b5},
                {4, 5, 0x9db99},
                {4, 5, 0x69996},
                {3, 5, 0x6ba4},
                {4, 5, 0x699a5},
                {3, 5, 0x6bad},
                {3, 5, 0x39ce},
                {3, 5, 0x7492},
                {4, 5, 0x99997},
                {3, 5, 0x5b6a},
                {5, 5, 0x118d6aa},
                {3, 5, 0x5aad},
                {3, 5, 0x5a92},
                {3, 6, 0x394a7},
                {2, 7, 0x3aab},
                {3, 5, 0x4889},
                {2, 7, 0x3557},
                {3, 2, 0x15},
                {3, 6, 0x7},
                {5, 2, 0x104},
                {3, 5, 0xeb},
                {3, 5, 0x49ae},
                {3, 5, 0xe3},
                {3, 5, 0x12eb},
                {3, 5, 0x7e3},
                {3, 5, 0x15d2},
                {3, 7, 0x3ace},
                {3, 5, 0x49ad},
                {1, 5, 0x17},
                {2, 7, 0x1356},
                {3, 5, 0x4975},
                {2, 5, 0x2a9},
                {5, 5, 0x6ab5},
                {3, 5, 0x1ad},
                {3, 5, 0xaa},
                {3, 7, 0x6ba4},
                {3, 7, 0x3ac9},
                {3, 5, 0x174},
                {3, 5, 0xfe},
                {3, 5, 0x2e92},
                {3, 5, 0x16b},
                {3, 5, 0x16a},
                {5, 5, 0x46aa},
                {3, 5, 0x155},
                {3, 7, 0x5ace},
                {3, 5, 0xee7},
                {3, 7, 0x52891},
                {1, 7, 0x7f},
                {3, 7, 0x112294},
                {5, 5, 0x22a2},
            },
        };
    }

    for(sint i = 0; i < text.length; i++) {
        uchar ch = text.buffer[i];
        if(ch < ' ' && !settings->ignore_special) {
            if     (ch == '\t')
                cursor->x += settings->tab_width * used_font->letter[0].width;
            else if(ch == '\n') {
                cursor->x = 0;
                cursor->y += used_font->line_height;
                if(cursor->y > out.size.h) return;
            }
        } else if(' ' <= ch && ch <= '~') {
            ch -= ' ';
            ulong data = used_font->letter[ch].data;
            for(sint y = used_font->letter[ch].start_y; data; y--) {
            for(sint x = used_font->letter[ch].width;   x > 0; x--) {
                if(data & 1)
                    draw_pixel(out, v2di(x + cursor->x, y + cursor->y), color);
                data >>= 1;
            }}
            cursor->x += used_font->letter[ch].width + 1;
        }
    }
}

#undef v
