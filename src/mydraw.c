/******************************************************************************/
// Syndicate Wars Fan Expansion, source port of the classic game from Bullfrog.
/******************************************************************************/
/** @file mydraw.c
 *     Modified drawing routines adjusted for the specific app.
 * @par Purpose:
 *     Functions which one of original devs apparently considered his.
 * @par Comment:
 *     None.
 * @author   Tomasz Lis
 * @date     22 Apr 2024 - 28 Sep 2024
 * @par  Copying and copyrights:
 *     This program is free software; you can redistribute it and/or modify
 *     it under the terms of the GNU General Public License as published by
 *     the Free Software Foundation; either version 2 of the License, or
 *     (at your option) any later version.
 */
/******************************************************************************/
#include "mydraw.h"

#include "bffont.h"
#include "bfsprite.h"
#include "bftext.h"

#include "bfscreen.h"
#include "bfsprite.h"

#include "display.h"
#include "game.h"
#include "game_data.h"
#include "game_options.h"
#include "game_sprts.h"
#include "swlog.h"
#include "util.h"
/******************************************************************************/
const TbPixel text_colours[] = {
  0x32, 0xF4, 0xB0, 0xAE, 0x57, 0xF7, 0xF6, 0xF5,
  0xF8, 0xDA, 0x32, 0xAE, 0xAF, 0xB0, 0x32, 0x00,
};

ushort my_font_flags = MyFF_NONE;
ubyte byte_197160 = 0;

int menu_ui_scale(void)
{
    int sw, sh, sx, sy;

    /* Briefing uses SCRT_MISSION too, but it is still the purple menu.
       The tactical view sizes its own panels, so leave that at 1:1. */
    if (ingame.DisplayMode != DpM_PURPLEMNU)
        return 1;

    /* Use the full screen, not the current clip window. City markers and
     * other map drawing run while the clip is the panel, and that panel is
     * smaller than 640x480 so a window-based scale collapses to 1. */
    sw = lbDisplay.GraphicsScreenWidth;
    sh = lbDisplay.GraphicsScreenHeight;
    if (sw < 640 || sh < 480)
        return 1;

    sx = sw / 640;
    sy = sh / 480;
    if (sy < sx)
        sx = sy;
    if (sx < 1)
        sx = 1;
    return sx;
}

int menu_ui_mul(int design_px)
{
    return design_px * menu_ui_scale();
}

ubyte my_char_to_upper(ubyte c)
{
    return fontchrtoupper(c);
}

u32 my_str_len(const char *t)
{
    return strlen(t);
}

void my_str_to_upper(char *t)
{
    while (*t != '\0') {
        *t = fontchrtoupper(*t);
        t++;
    }
}

int font_word_length(const char *text)
{
    const ubyte *p;
    int len;

    len = 0;
    for (p = (const ubyte *)text; *p != '\0'; p++)
    {
        const struct TbSprite *spr;

        if (*p == 32)
            break;
        spr = LbFontCharSprite(small_font, *p);
        len += spr->SWidth;
    }
    return len;
}

TbBool my_font_prefer_upper_case(const struct TbSprite *p_font)
{
    return (p_font == small_font);
}

static void font_metrics_from_loaded(const struct TbSprite *p_font,
  short *p_native_scale, short *p_yshift, short *p_pad_top, short *p_pad_bot)
{
    short style = 0, detail = 0;
    short nscale = 1, ys = 0, pt = 0, pb = 0;

    if (!get_loaded_font_meta(p_font, &style, &detail)) {
        if (p_native_scale != NULL) *p_native_scale = 1;
        if (p_yshift != NULL) *p_yshift = 0;
        if (p_pad_top != NULL) *p_pad_top = 0;
        if (p_pad_bot != NULL) *p_pad_bot = 0;
        return;
    }

    if (style == 1) {
        if (detail == 0) {
            ys = 2; pt = 2; pb = 1;
        } else {
            ys = 4; pt = 4; pb = 1;
        }
    } else if (style == 0 || style == 2) {
        if (detail == 0) {
            ys = 1; pt = 1; pb = 0;
        } else if (detail == 1) {
            ys = 2; pt = 2; pb = 1;
        } else if (detail == 2) {
            ys = 3; pt = 3; pb = 1;
        } else if (detail == 3) {
            ys = 3; pt = 3; pb = 2;
        } else if (detail == 7) {
            ys = 6; pt = 6; pb = 4;
        } else {
            ys = 12; pt = 12; pb = 8;
        }
    }

    if (p_font == small_font || p_font == small2_font) {
        if (detail >= 7) nscale = 8;
        else if (detail >= 3) nscale = 4;
        else if (detail == 2) nscale = 3;
        else if (detail == 1) nscale = 2;
        else nscale = 1;
    } else if (p_font == small_med_font) {
        if (style == 0 && detail == 2) nscale = 2;
        else if ((style == 0 && detail == 3) || (style == 1 && detail == 2)) nscale = 3;
        else nscale = 1;
    } else if (p_font == med_font || p_font == med2_font) {
        if (detail >= 15) nscale = 8;
        else if (detail >= 7) nscale = 4;
        else if (detail >= 3) nscale = 2;
        else nscale = 1;
    } else if (p_font == big_font) {
        if (style == 0 && detail >= 15) nscale = 4;
        else if (style == 0 && detail >= 7) nscale = 2;
        else nscale = 1;
    }

    if (p_native_scale != NULL) *p_native_scale = nscale;
    if (p_yshift != NULL) *p_yshift = ys;
    if (p_pad_top != NULL) *p_pad_top = pt;
    if (p_pad_bot != NULL) *p_pad_bot = pb;
}

int menu_font_draw_units(const struct TbSprite *p_font)
{
    int ui_scale;
    short native_scale = 1;

    ui_scale = menu_ui_scale();
    if (ui_scale <= 1)
        return 16;

    font_metrics_from_loaded(p_font, &native_scale, NULL, NULL, NULL);
    if (native_scale <= 0)
        native_scale = 1;
    return (16 * ui_scale) / native_scale;
}

int menu_fe_icons_draw_units(void)
{
    int ui_scale;
    short scale;

    ui_scale = menu_ui_scale();
    scale = fe_icons_sprites_scale;
    if (scale < 2)
        scale = 2;
    return (32 * ui_scale + scale / 2) / scale;
}

int menu_fe_icons_dim(int px)
{
    return (px * menu_fe_icons_draw_units()) / 16;
}

int menu_font_yshift(const struct TbSprite *p_font, uchar c)
{
    short ys = 0;

    (void)c;
    font_metrics_from_loaded(p_font, NULL, &ys, NULL, NULL);
    return (ys * menu_font_draw_units(p_font)) / 16;
}

ubyte my_char_padding_top(uchar c)
{
    short pt = 0;

    if (lbFontPtr == small_med_font && c >= 97 && c <= 122)
        return 0;
    font_metrics_from_loaded(lbFontPtr, NULL, NULL, &pt, NULL);
    return (ubyte)pt;
}

ubyte my_char_padding_bottom(uchar c)
{
    short pb = 0;

    if (lbFontPtr == small_med_font && c >= 97 && c <= 122)
        return 0;
    font_metrics_from_loaded(lbFontPtr, NULL, NULL, NULL, &pb);
    return (ubyte)pb;
}

ubyte my_char_height(uchar c)
{
    int h;

    h = LbSprFontCharHeight(lbFontPtr, c)
      - my_char_padding_top(c)
      - my_char_padding_bottom(c);
    h = (h * menu_font_draw_units(lbFontPtr)) / 16;
    if (h > 255)
        h = 255;
    return h;
}

/** Glyph advance in the same pixels as the current text window. */
static int menu_layout_char_width(ulong chr)
{
    return (LbTextCharWidth(chr) * menu_font_draw_units(lbFontPtr)) / 16;
}

ubyte my_char_width(uchar c)
{
    int w;

    if ((my_font_flags & MyFF_UPPERCASE) != 0) {
        c = my_char_to_upper(c);
    }
    w = menu_layout_char_width(c);
    if (w > 255)
        w = 255;
    return w;
}


u32 my_string_width(const char *text)
{
    const char *p_chr;
    u32 str_w;
    ubyte c;

    if (my_font_prefer_upper_case(lbFontPtr))
        my_font_flags |= MyFF_UPPERCASE;
    else
        my_font_flags &= ~MyFF_UPPERCASE;

    str_w = 0;
    for (p_chr = text; *p_chr != '\0'; p_chr++)
    {
        c = *p_chr;
        if (c > 31)
        {
            str_w += my_char_width(c);
        }
    }
    return str_w;
}

ushort my_count_lines(const char *text)
{
    int pos, line_beg_pos, last_brkpoint_pos;
    int txline_len, last_brkpoint_lnlen;
    ushort nlines;
    ubyte chr;

    pos = 0;
    nlines = 0;
    if (text == NULL)
        return 1;

    last_brkpoint_lnlen = 0;
    txline_len = 0;
    last_brkpoint_pos = 0;
    line_beg_pos = 0;
    while ( 1 )
    {
        chr = text[pos++];
        if (chr == '\0')
            return nlines + 1;
        if (lbFontPtr != small_med_font || language_3str[0] != 'e')
        {
            chr = fontchrtoupper(chr);
        }
        if (chr == 0x0E) // skip next char
        {
            pos++;
        }
        else if ((chr == ' ') || (chr == '-'))
        {
            last_brkpoint_pos = pos;
            last_brkpoint_lnlen = txline_len;
        }
        else if (chr == '\n')
        {
            if (text[pos] != '\0')
                nlines++;
            line_beg_pos = pos;
            last_brkpoint_pos = pos;
            txline_len = 0;
        }
        if (chr >= 0x0E)
        {
            txline_len += menu_layout_char_width(chr);
        }

      if (txline_len > (text_window_x2 - text_window_x1))
      {
        if (last_brkpoint_pos == line_beg_pos)
        {
            // No to finish a word place, but also no position for proper
            // word break. Back any control chars, and just break where we are.
            do {
                pos--;
            } while (text[pos] < 0x1F);
            do {
                pos--;
            } while (text[pos] < 0x1F);
            last_brkpoint_pos = pos;
            line_beg_pos = pos;
            nlines++;
            txline_len = 0;
            last_brkpoint_lnlen = 0;
        }
        else
        {
            line_beg_pos = last_brkpoint_pos;
            txline_len -= last_brkpoint_lnlen;
            nlines++;
            if (text[last_brkpoint_pos - 1] == ' ') {
                txline_len -= menu_layout_char_width(' ');
            }
        }
      }
    }
    return 1;
}

/** Parse control char from given string, return num bytes recognized.
 */
static ubyte my_draw_apply_control_char(const char *ctext)
{
    ubyte cc;

    cc = (ubyte)ctext[0];

    if (cc == 0x01)
    {
        if ((lbDisplay.DrawFlags & Lb_SPRITE_TRANSPAR4) != 0) {
            lbDisplay.DrawFlags &= ~Lb_SPRITE_TRANSPAR4;
        } else {
            lbDisplay.DrawFlags |= Lb_SPRITE_TRANSPAR4;
        }
        return 1;
    }
    if (cc == 0x0C)
    {
        if ((lbDisplay.DrawFlags & Lb_TEXT_ONE_COLOR) != 0) {
            lbDisplay.DrawFlags &= Lb_TEXT_ONE_COLOR;
        } else {
            lbDisplay.DrawFlags |= Lb_TEXT_ONE_COLOR;
        }
        return 1;
    }
    if (cc == 0x0E)
    {
        lbDisplay.DrawColour = text_colours[ctext[1] - 1];
        return 2;
    }
    if (cc == 0x1B)
    {
        lbDisplay.DrawFlags |= Lb_TEXT_ONE_COLOR;
        return 1;
    }
    if (cc == 0x1C)
    {
        lbDisplay.DrawFlags &= ~Lb_TEXT_ONE_COLOR;
        return 1;
    }
    if (cc == 0x1E)
    {
        lbDisplay.DrawFlags &= ~Lb_SPRITE_TRANSPAR4;
        return 1;
    }
    return 0;
}

static short my_draw_one_char(short x, short y, char c)
{
    ubyte uc;
    short dy;

    uc = (ubyte)c;
    if ((my_font_flags & MyFF_UPPERCASE) != 0) {
        uc = fontchrtoupper(c);
    }
    dy = menu_font_yshift(lbFontPtr, uc);

    {
        const struct TbSprite *spr;
        int units;

        spr = LbFontCharSprite(lbFontPtr, uc);
        units = menu_font_draw_units(lbFontPtr);
        if ((lbDisplay.DrawFlags & Lb_TEXT_ONE_COLOR) != 0) {
            if (units == 16)
                LbSpriteDrawOneColour(x, y - dy, spr, lbDisplay.DrawColour);
            else
                LbSpriteDrawResizedOneColour(x, y - dy, units, spr, lbDisplay.DrawColour);
        } else {
            if (units == 16)
                LbSpriteDraw(x, y - dy, spr);
            else
                LbSpriteDrawResized(x, y - dy, units, spr);
        }
    }
    return my_char_width(uc);
}

/** Draw characters from `text` between `k_beg` and `k_end`, minding control sequences.
 */
static short my_draw_chunk(short x, short y, short tot_width,
  const char *text, short k_beg, short k_end)
{
    short cx, k;

    cx = x;
    if ((lbDisplay.DrawFlags & Lb_TEXT_HALIGN_RIGHT) != 0)
    {
        cx += (tot_width);
    }
    else if ((lbDisplay.DrawFlags & Lb_TEXT_HALIGN_CENTER) != 0)
    {
        cx += (tot_width >> 1);
    }

    for (k = k_beg; k < k_end; k++)
    {
        char c;
        ubyte nb;

        c = text[k];
        if ((ubyte)c <= 0x1f)
        {
            nb = my_draw_apply_control_char(&text[k]);
            if (nb > 1)
                k += nb - 1;
        }
        else
        {
            cx += my_draw_one_char(cx, y, c);
        }
    }

    return cx - x;
}

/** Skips characters from `text` between `k_beg` and `k_end`, minding control sequences.
 *
 * Replacement for `my_draw_chunk()` when the actual drawing should not be performed.
 */
static void my_skip_chunk(short x, short y, short tot_width,
  const char *text, short k_beg, short k_end)
{
    short k;

    for (k = k_beg; k < k_end; k++)
    {
        char c;
        ubyte nb;

        c = text[k];
        if ((ubyte)c <= 0x1f)
        {
            nb = my_draw_apply_control_char(&text[k]);
            if (nb > 1)
                k += nb - 1;
        }
    }
}

ushort my_draw_text(short x, short y, const char *text, ushort startline)
{
    int beg_x, scr_x;
    ubyte uch;
    int ck_end;
    int ck_width, cur_ck_width;
    ushort fin_ck_width;
    ushort ck_beg, pv_ck_end;
    short scr_y;
    ushort wndw_width;
    int cur_line;

    ck_end = 0;
    cur_line = 0;
    ck_width = 0;
    cur_ck_width = 0;
    if (text == NULL)
        return 0;
    pv_ck_end = 0;
    beg_x = text_window_x1 + x;
    scr_x = beg_x;
    scr_y = text_window_y1 + y;
    wndw_width = text_window_x2 - scr_x;
    ck_beg = 0;

    if (my_font_prefer_upper_case(lbFontPtr))
        my_font_flags |= MyFF_UPPERCASE;
    else
        my_font_flags &= ~MyFF_UPPERCASE;

    while ( 1 )
    {
        uch = text[ck_end++];
        if (uch == '\0')
            break;
        if ((my_font_flags & MyFF_UPPERCASE) != 0) {
            uch = fontchrtoupper(uch);
        }

        if (uch == 0x0A)
        {
            if (cur_line < startline)
            {
                my_skip_chunk(scr_x, scr_y, wndw_width - cur_ck_width, text, ck_beg, ck_end - 1);
            }
            else
            {
                if (scr_y >= text_window_y1) {
                    scr_x += my_draw_chunk(scr_x, scr_y, wndw_width - cur_ck_width, text, ck_beg, ck_end - 1);
                }
                scr_y += my_char_height('A') + byte_197160;
                if (scr_y + my_char_height('A') > text_window_y2)
                    return cur_line;
            }

            scr_x = beg_x;
            if (text[ck_end] != '\0')
                  ++cur_line;
            ck_beg = ck_end;
            pv_ck_end = ck_end;
            cur_ck_width = 0;
        }
        else if (uch == 0x0E)
        {
            ck_end++;
        }
        if (uch > 0x1F)
        {
            if (uch == '-')
            {
                pv_ck_end = ck_end;
                ck_width = cur_ck_width + menu_layout_char_width(uch);
            }
            else if (uch == ' ')
            {
                pv_ck_end = ck_end;
                ck_width = cur_ck_width;
            }
            cur_ck_width += menu_layout_char_width(uch);
        }

        if ((ushort)cur_ck_width > wndw_width)
        {
          if (pv_ck_end == ck_beg)
          {
            uch = text[ck_end];
            if (uch != '\0') {
                cur_ck_width -= menu_layout_char_width(uch);
            }

            // go back with ck_end to the previous non-control char
            do {
                ck_end--;
            } while ((ubyte)text[ck_end] <= 0x1F);

            uch = text[ck_end];
            fin_ck_width = cur_ck_width - menu_layout_char_width(uch);

            // go back with ck_end to the previous non-control char again
            do {
                ck_end--;
            } while ((ubyte)text[ck_end] <= 0x1F);

            uch = text[ck_end];
            fin_ck_width = fin_ck_width - menu_layout_char_width(uch);
            fin_ck_width = fin_ck_width + menu_layout_char_width('-');

            if (startline > cur_line)
            {
                my_skip_chunk(scr_x, scr_y, wndw_width - fin_ck_width, text, ck_beg, ck_end - 1);
            }
            else
            {
                if (scr_y >= text_window_y1) {
                    scr_x += my_draw_chunk(scr_x, scr_y, wndw_width - fin_ck_width, text, ck_beg, ck_end);
                    scr_x += my_draw_one_char(scr_x, scr_y, '-');
                }
                scr_y += my_char_height('A') + byte_197160;
                if (scr_y + my_char_height('A') > text_window_y2)
                    return cur_line;
            }

            pv_ck_end = ck_end;
            ck_width = 0;
            cur_ck_width = 0;
          }
          else
          {
            if (cur_line < startline)
            {
                my_skip_chunk(scr_x, scr_y, wndw_width - ck_width, text, ck_beg, ck_end - 1);
            }
            else
            {
                if (scr_y >= text_window_y1) {
                    scr_x += my_draw_chunk(scr_x, scr_y, wndw_width - ck_width, text, ck_beg, pv_ck_end);
                }
                scr_y += my_char_height('A') + byte_197160;
                if (scr_y + my_char_height('A') > text_window_y2)
                    return cur_line;
            }


            cur_ck_width -= ck_width;
            if (text[pv_ck_end - 1] == ' ') {
              cur_ck_width -= menu_layout_char_width(' ');
            }
          }
          scr_x = beg_x;
          ck_beg = pv_ck_end;
          cur_line++;
        }
    }

    if (cur_line < startline)
    {
        my_draw_chunk(scr_x, scr_y, wndw_width - cur_ck_width, text, ck_beg, ck_end - 1);
    }
    else
    {
        if (scr_y >= text_window_y1) {
            scr_x += my_draw_chunk(scr_x, scr_y, wndw_width - cur_ck_width, text, ck_beg, ck_end - 1);
        }
        cur_line += 1;
    }
    return cur_line;
}

void my_preprocess_text(char *text)
{
    asm volatile ("call ASM_my_preprocess_text\n"
        :  : "a" (text));
}

/******************************************************************************/
