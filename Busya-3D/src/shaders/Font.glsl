// -------------------------------------------- //
// (c) Команда MahBase 2025 - 2026              //
// https://mahbase.by/                          //
//                                              //
// Проект BitLoom Engine.                       //
// Распространение исходного кода данного       //
// проекта запрещено.                           //
//                                              //
// Вклад в этот исходный файл внесли:           //
// Кит [im@mahbase.by], (c) 2025, 2026          //
// -------------------------------------------- //

#define DOWN_SCALE 1.5

#define MAX_INT_DIGITS 4

#define CHAR_SIZE vec2(8, 12)
#define CHAR_SPACING vec2(8, 12)

#define STRWIDTH(c) (c * CHAR_SPACING.x)
#define STRHEIGHT(c) (c * CHAR_SPACING.y)

#define NORMAL 0
#define INVERT 1
#define UNDERLINE 2

int TEXT_MODE = NORMAL;

/*
--------
-###----
##-##---
##-##---
-###----
#####-#-
##-####-
##--##--
##-###--
-###-##-
--------
--------

00000000
01110000
11011000
11011000
01110000
11111010
11011110
11001100
11011100
01110110
00000000
00000000

// Разбиваем букву из бинарного кода на 4 части и превращаем их в Шеснадцатиричное число 
00000000
01110000 -> 00000000 01110000 11011000 -> 0x0070D8
11011000

11011000
01110000 -> 11011000 01110000 11111010 -> 0xD870FA
11111010

11011110
11001100 -> 11011110 11001100 11011100 -> 0xDECCDC
11011100

01110110
00000000 -> 01110110 00000000 00000000 -> 0x760000
00000000

// И записываем шеснадцатеричные числа в переменную для каждой буквы
vec4(0x0070D8,0xD870FA,0xDECCDC,0x760000)
*/

ivec4 ch_spc = ivec4(0x000000,0x000000,0x000000,0x000000);
ivec4 ch_exc = ivec4(0x003078,0x787830,0x300030,0x300000);
ivec4 ch_quo = ivec4(0x006666,0x662400,0x000000,0x000000);
ivec4 ch_hsh = ivec4(0x006C6C,0xFE6C6C,0x6CFE6C,0x6C0000);
ivec4 ch_dol = ivec4(0x30307C,0xC0C078,0x0C0CF8,0x303000);
ivec4 ch_pct = ivec4(0x000000,0xC4CC18,0x3060CC,0x8C0000);
ivec4 ch_amp = ivec4(0x0070D8,0xD870FA,0xDECCDC,0x760000);
ivec4 ch_apo = ivec4(0x003030,0x306000,0x000000,0x000000);
ivec4 ch_lbr = ivec4(0x000C18,0x306060,0x603018,0x0C0000);
ivec4 ch_rbr = ivec4(0x006030,0x180C0C,0x0C1830,0x600000);
ivec4 ch_ast = ivec4(0x000000,0x663CFF,0x3C6600,0x000000);
ivec4 ch_crs = ivec4(0x000000,0x18187E,0x181800,0x000000);
ivec4 ch_com = ivec4(0x000000,0x000000,0x000038,0x386000);
ivec4 ch_dsh = ivec4(0x000000,0x0000FE,0x000000,0x000000);
ivec4 ch_per = ivec4(0x000000,0x000000,0x000038,0x380000);
ivec4 ch_lsl = ivec4(0x000002,0x060C18,0x3060C0,0x800000);
ivec4 ch_0 = ivec4(0x007CC6,0xD6D6D6,0xD6D6C6,0x7C0000);
ivec4 ch_1 = ivec4(0x001030,0xF03030,0x303030,0xFC0000);
ivec4 ch_2 = ivec4(0x0078CC,0xCC0C18,0x3060CC,0xFC0000);
ivec4 ch_3 = ivec4(0x0078CC,0x0C0C38,0x0C0CCC,0x780000);
ivec4 ch_4 = ivec4(0x000C1C,0x3C6CCC,0xFE0C0C,0x1E0000);
ivec4 ch_5 = ivec4(0x00FCC0,0xC0C0F8,0x0C0CCC,0x780000);
ivec4 ch_6 = ivec4(0x003860,0xC0C0F8,0xCCCCCC,0x780000);
ivec4 ch_7 = ivec4(0x00FEC6,0xC6060C,0x183030,0x300000);
ivec4 ch_8 = ivec4(0x0078CC,0xCCEC78,0xDCCCCC,0x780000);
ivec4 ch_9 = ivec4(0x0078CC,0xCCCC7C,0x181830,0x700000);
ivec4 ch_col = ivec4(0x000000,0x383800,0x003838,0x000000);
ivec4 ch_scl = ivec4(0x000000,0x383800,0x003838,0x183000);
ivec4 ch_les = ivec4(0x000C18,0x3060C0,0x603018,0x0C0000);
ivec4 ch_equ = ivec4(0x000000,0x007E00,0x7E0000,0x000000);
ivec4 ch_grt = ivec4(0x006030,0x180C06,0x0C1830,0x600000);
ivec4 ch_que = ivec4(0x0078CC,0x0C1830,0x300030,0x300000);
ivec4 ch_ats = ivec4(0x007CC6,0xC6DEDE,0xDEC0C0,0x7C0000);
ivec4 ch_A = ivec4(0x003078,0xCCCCCC,0xFCCCCC,0xCC0000);
ivec4 ch_B = ivec4(0x00FC66,0x66667C,0x666666,0xFC0000);
ivec4 ch_C = ivec4(0x003C66,0xC6C0C0,0xC0C666,0x3C0000);
ivec4 ch_D = ivec4(0x00F86C,0x666666,0x66666C,0xF80000);
ivec4 ch_E = ivec4(0x00FE62,0x60647C,0x646062,0xFE0000);
ivec4 ch_F = ivec4(0x00FE66,0x62647C,0x646060,0xF00000);
ivec4 ch_G = ivec4(0x003C66,0xC6C0C0,0xCEC666,0x3E0000);
ivec4 ch_H = ivec4(0x00CCCC,0xCCCCFC,0xCCCCCC,0xCC0000);
ivec4 ch_I = ivec4(0x007830,0x303030,0x303030,0x780000);
ivec4 ch_J = ivec4(0x001E0C,0x0C0C0C,0xCCCCCC,0x780000);
ivec4 ch_K = ivec4(0x00E666,0x6C6C78,0x6C6C66,0xE60000);
ivec4 ch_L = ivec4(0x00F060,0x606060,0x626666,0xFE0000);
ivec4 ch_M = ivec4(0x00C6EE,0xFEFED6,0xC6C6C6,0xC60000);
ivec4 ch_N = ivec4(0x00C6C6,0xE6F6FE,0xDECEC6,0xC60000);
ivec4 ch_O = ivec4(0x00386C,0xC6C6C6,0xC6C66C,0x380000);
ivec4 ch_P = ivec4(0x00FC66,0x66667C,0x606060,0xF00000);
ivec4 ch_Q = ivec4(0x00386C,0xC6C6C6,0xCEDE7C,0x0C1E00);
ivec4 ch_R = ivec4(0x00FC66,0x66667C,0x6C6666,0xE60000);
ivec4 ch_S = ivec4(0x0078CC,0xCCC070,0x18CCCC,0x780000);
ivec4 ch_T = ivec4(0x00FCB4,0x303030,0x303030,0x780000);
ivec4 ch_U = ivec4(0x00CCCC,0xCCCCCC,0xCCCCCC,0x780000);
ivec4 ch_V = ivec4(0x00CCCC,0xCCCCCC,0xCCCC78,0x300000);
ivec4 ch_W = ivec4(0x00C6C6,0xC6C6D6,0xD66C6C,0x6C0000);
ivec4 ch_X = ivec4(0x00CCCC,0xCC7830,0x78CCCC,0xCC0000);
ivec4 ch_Y = ivec4(0x00CCCC,0xCCCC78,0x303030,0x780000);
ivec4 ch_Z = ivec4(0x00FECE,0x981830,0x6062C6,0xFE0000);
ivec4 ch_lsb = ivec4(0x003C30,0x303030,0x303030,0x3C0000);
ivec4 ch_rsl = ivec4(0x000080,0xC06030,0x180C06,0x020000);
ivec4 ch_rsb = ivec4(0x003C0C,0x0C0C0C,0x0C0C0C,0x3C0000);
ivec4 ch_pow = ivec4(0x10386C,0xC60000,0x000000,0x000000);
ivec4 ch_usc = ivec4(0x000000,0x000000,0x000000,0x00FF00);
ivec4 ch_a = ivec4(0x000000,0x00780C,0x7CCCCC,0x760000);
ivec4 ch_b = ivec4(0x00E060,0x607C66,0x666666,0xDC0000);
ivec4 ch_c = ivec4(0x000000,0x0078CC,0xC0C0CC,0x780000);
ivec4 ch_d = ivec4(0x001C0C,0x0C7CCC,0xCCCCCC,0x760000);
ivec4 ch_e = ivec4(0x000000,0x0078CC,0xFCC0CC,0x780000);
ivec4 ch_f = ivec4(0x00386C,0x6060F8,0x606060,0xF00000);
ivec4 ch_g = ivec4(0x000000,0x0076CC,0xCCCC7C,0x0CCC78);
ivec4 ch_h = ivec4(0x00E060,0x606C76,0x666666,0xE60000);
ivec4 ch_i = ivec4(0x001818,0x007818,0x181818,0x7E0000);
ivec4 ch_j = ivec4(0x000C0C,0x003C0C,0x0C0C0C,0xCCCC78);
ivec4 ch_k = ivec4(0x00E060,0x60666C,0x786C66,0xE60000);
ivec4 ch_l = ivec4(0x007818,0x181818,0x181818,0x7E0000);
ivec4 ch_m = ivec4(0x000000,0x00FCD6,0xD6D6D6,0xC60000);
ivec4 ch_n = ivec4(0x000000,0x00F8CC,0xCCCCCC,0xCC0000);
ivec4 ch_o = ivec4(0x000000,0x0078CC,0xCCCCCC,0x780000);
ivec4 ch_p = ivec4(0x000000,0x00DC66,0x666666,0x7C60F0);
ivec4 ch_q = ivec4(0x000000,0x0076CC,0xCCCCCC,0x7C0C1E);
ivec4 ch_r = ivec4(0x000000,0x00EC6E,0x766060,0xF00000);
ivec4 ch_s = ivec4(0x000000,0x0078CC,0x6018CC,0x780000);
ivec4 ch_t = ivec4(0x000020,0x60FC60,0x60606C,0x380000);
ivec4 ch_u = ivec4(0x000000,0x00CCCC,0xCCCCCC,0x760000);
ivec4 ch_v = ivec4(0x000000,0x00CCCC,0xCCCC78,0x300000);
ivec4 ch_w = ivec4(0x000000,0x00C6C6,0xD6D66C,0x6C0000);
ivec4 ch_x = ivec4(0x000000,0x00C66C,0x38386C,0xC60000);
ivec4 ch_y = ivec4(0x000000,0x006666,0x66663C,0x0C18F0);
ivec4 ch_z = ivec4(0x000000,0x00FC8C,0x1860C4,0xFC0000);
ivec4 ch_lpa = ivec4(0x001C30,0x3060C0,0x603030,0x1C0000);
ivec4 ch_bar = ivec4(0x001818,0x181800,0x181818,0x180000);
ivec4 ch_rpa = ivec4(0x00E030,0x30180C,0x183030,0xE00000);
ivec4 ch_tid = ivec4(0x0073DA,0xCE0000,0x000000,0x000000);
ivec4 ch_lar = ivec4(0x000000,0x10386C,0xC6C6FE,0x000000);

ivec4 rus_A = ivec4(0x0,0x102844,0x82FE82,0x820000);
ivec4 rus_B = ivec4(0x0,0xFE8080,0xFE8282,0xFE0000);
ivec4 rus_V = ivec4(0x0,0xFC8282,0xFC8682,0xFE0000);
ivec4 rus_G = ivec4(0x0,0xFEC0C0,0xC0C0C0,0xC00000);
ivec4 rus_D = ivec4(0x0,0x386C44,0x444444,0xFE8200);
ivec4 rus_YE = ivec4(0x0,0xFE80,0x80FE80,0xFE0000);
ivec4 rus_YO = ivec4(0x66,0xFE80,0x80FE80,0xFE0000);
ivec4 rus_ZH = ivec4(0x0,0x925438,0x103854,0x920000);
ivec4 rus_Z = ivec4(0x0,0xFC0202,0xFC0202,0xFC0000);
ivec4 rus_I = ivec4(0x0,0x82868A,0x92A2C2,0x820000);
ivec4 rus_Y = ivec4(0x38,0x82868A,0x92A2C2,0x820000);
ivec4 rus_K = ivec4(0x0,0x8688B0,0xC0A098,0x860000);
ivec4 rus_M = ivec4(0x0,0x82C6AA,0x928282,0x820000);
ivec4 rus_L = ivec4(0x0,0x60A,0x122242,0x820000); // ...
ivec4 rus_N = ivec4(0x0,0x828282,0xFE8282,0x820000);
ivec4 rus_O = ivec4(0x0,0x7C8282,0x828282,0x7C0000);
ivec4 rus_P = ivec4(0x0,0xFE8282,0x828282,0x820000);
ivec4 rus_R = ivec4(0x0,0xFC8282,0xFC8080,0x800000);
ivec4 rus_S = ivec4(0x0,0x7E8080,0x808080,0x7E0000);
ivec4 rus_T = ivec4(0x0,0xFE1010,0x101010,0x100000);
ivec4 rus_U = ivec4(0x0,0x828282,0x827E02,0xFC0000);
ivec4 rus_F = ivec4(0x10,0x7C9292,0x7C1010,0x100000);
ivec4 rus_H = ivec4(0x0,0x824428,0x102844,0x820000);
ivec4 rus_C = ivec4(0x0,0x828282,0x828282,0xFF0300);
ivec4 rus_CH = ivec4(0x0,0x828282,0x7E0202,0x20000);
ivec4 rus_SH = ivec4(0x0,0x929292,0x929292,0xFE0000);
ivec4 rus_SCH = ivec4(0x0,0x929292,0x929292,0xFF0300);
ivec4 rus_TVERDI_ZNAK = ivec4(0x0,0xC04040,0x407C42,0x7C0000);
ivec4 rus_bI = ivec4(0x0,0x828282,0xF28A8A,0xF20000);
ivec4 rus_MYAGKI_ZNAK = ivec4(0x0,0x808080,0x80FC82,0xFC0000);
ivec4 rus_E = ivec4(0x0,0xFC0602,0xFE0206,0xFC0000);
ivec4 rus_YU = ivec4(0x0,0x9E9292,0xF29292,0x9E0000);
ivec4 rus_YA = ivec4(0x0,0x7E8282,0x7E2242,0x820000);

ivec4 rus_a = ivec4(0x0,0x38C6,0x67E86,0x7B0000); 
ivec4 rus_b = ivec4(0x0,0x3EC0,0xC0FCC2,0xFC0000);
ivec4 rus_v = ivec4(0x0,0xFC82,0x86F882,0xFC0000);
ivec4 rus_g = ivec4(0x0,0xFEC0,0xC0C0C0,0xC00000);
ivec4 rus_d = ivec4(0x0,0x3E36,0x66C6FE,0xC38300);
ivec4 rus_ye = ivec4(0x0,0x3CC6,0xFEC0C6,0x3C0000);
ivec4 rus_yo = ivec4(0x66,0x3CC6,0xFEC0C6,0x3C0000);
ivec4 rus_zh = ivec4(0x0,0xD654,0x5438D4,0x940000);
ivec4 rus_z = ivec4(0x0,0xF806,0x63806,0xF80000);
ivec4 rus_i = ivec4(0x0,0xC6CE,0xD6E6C6,0xC60000);
ivec4 rus_y = ivec4(0x3C,0xC6CE,0xD6E6C6,0xC60000);
ivec4 rus_k = ivec4(0x0,0xC6C8,0xD0E0D8,0xC60000);
ivec4 rus_m = ivec4(0x0,0xEEBA,0x929282,0x820000);
ivec4 rus_l = ivec4(0x0,0x60A,0x122242,0x820000);
ivec4 rus_n = ivec4(0x0,0x8282,0xFE8282,0x820000);
ivec4 rus_o = ivec4(0x0,0x7C82,0x828282,0x7C0000);
ivec4 rus_p = ivec4(0x0,0xFE82,0x828282,0x820000);
ivec4 rus_r = ivec4(0x0,0xFC82,0x828282,0xFC8080);
ivec4 rus_s = ivec4(0x0,0x7E80,0x808080,0x7E0000);
ivec4 rus_t = ivec4(0x0,0xFE10,0x101010,0x100000);
ivec4 rus_u = ivec4(0x0,0xC2C2,0xC2C2E2,0x7E02FE);
ivec4 rus_f = ivec4(0x0,0x107C92,0x929292,0x7C1010);
ivec4 rus_h = ivec4(0x0,0x8448,0x303048,0x840000);
ivec4 rus_c = ivec4(0x0,0x8282,0x828282,0xFE0300);
ivec4 rus_ch = ivec4(0x0,0x8282,0xC27E02,0x20000);
ivec4 rus_sh = ivec4(0x0,0x9292,0x929292,0xFE0000);
ivec4 rus_sch = ivec4(0x0,0x9292,0x929292,0xFE0300);
ivec4 rus_tverdi_znak = ivec4(0x0,0xC040,0x407C42,0x7C0000);
ivec4 rus_bl = ivec4(0x0,0x8282,0xF28A8A,0xF20000);
ivec4 rus_myagki_znak = ivec4(0x0,0x8080,0x80FC82,0xFC0000);
ivec4 rus_e = ivec4(0x0,0xFC06,0x2FE06,0xFC0000);
ivec4 rus_yu = ivec4(0x0,0x9E92,0x92F292,0x9E0000);
ivec4 rus_ya = ivec4(0x0,0x7E82,0x7E2242,0x820000);

vec2 res = vec2(0);
vec2 print_pos = vec2(0);

//Extracts bit b from the given number.
//Shifts bits right (num / 2^bit) then ANDs the result with 1 (mod(result,2.0)).
int extract_bit(int n, int b) {
    return (n >> clamp(b,-1,24)) & 1;
}

//Returns the pixel at uv in the given bit-packed sprite.
float sprite(ivec4 spr, vec2 size, vec2 uv) {
    uv = floor(uv);
    
    //Calculate the bit to extract (x + y * width) (flipped on x-axis)
    int bit = int((size.x-uv.x-1.0) + uv.y * size.x);
    
    //Clipping bound to remove garbage outside the sprite's boundaries.
    bool bounds = all(greaterThanEqual(uv,vec2(0))) && all(lessThan(uv,size));
    
    int pixels = 0;

    if (bounds) {
        pixels += extract_bit(spr.x, bit - 72);
        pixels += extract_bit(spr.y, bit - 48);
        pixels += extract_bit(spr.z, bit - 24);
        pixels += extract_bit(spr.w, bit - 00);
    }
    
    return float(pixels);
}

//Prints a character and moves the print position forward by 1 character width.
float char(ivec4 ch, vec2 uv) {
    if( TEXT_MODE == INVERT )
    {
      //Inverts all of the bits in the character.
      ch = 0xFFFFFF-ch;
    }
    if( TEXT_MODE == UNDERLINE )
    {
      //Makes the bottom 8 bits all 1.
      //Shifts the bottom chunk right 8 bits to drop the lowest 8 bits,
      //then shifts it left 8 bits and adds 255 (binary 11111111).
      ch.w = (ch.w/256)*256 + 255;
    }

    float px = sprite(ch, CHAR_SIZE, uv - print_pos);
    print_pos.x += CHAR_SPACING.x;
    return px;
}

//Returns the digit sprite for the given number.
ivec4 get_digit(int d) {
    if(d == 0) return ch_0;
    if(d == 1) return ch_1;
    if(d == 2) return ch_2;
    if(d == 3) return ch_3;
    if(d == 4) return ch_4;
    if(d == 5) return ch_5;
    if(d == 6) return ch_6;
    if(d == 7) return ch_7;
    if(d == 8) return ch_8;
    if(d == 9) return ch_9;
    return ch_spc;
}

//Prints out the given number starting at pos.
float print_number(float number, int decimals, vec2 uv) {
    float result = 0.0;
    
    for(int i = 3;i >= -decimals;i--) {
        int digit = int(mod( number / pow(10.0, float(i)) , 10.0));
        
        if(i == -1) {
            //Add a decimal point.
            result += char(ch_per,uv);
        }
        
        if(abs(number) > pow(10.0, float(i)) || i == 0) {
            //Clip off leading zeros.
            result += char(get_digit(digit),uv);
        }
    }   
    return result;
}

float print_integer(float number, int zeros, vec2 uv) {
    float result = 0.0;
    
    for(int i = MAX_INT_DIGITS; i >= 0; i--) {
        int digit = int(mod( number / pow(10.0, float(i)) , 10.0));

        if(abs(number) > pow(10.0, float(i)) || zeros > i  || i == 0) {
            //Clip off leading zeros.
            result += char(get_digit(digit),uv);
        }
    }   
    return result;
}

//float print_integer(int number, int zeros, vec2 uv) {
//    return print_integer(float(number),zeros,uv);
//}

