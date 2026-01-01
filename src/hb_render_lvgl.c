#include "hb_shaper.h"
#include "lvgl.h"
#include <string.h>

void lv_draw_hb_text(const char *text, int x, int y, lv_obj_t *parent)
{
    hb_shape_result_t shaped = hb_shape_text(text);
    if(shaped.count == 0 || shaped.glyphs == NULL) {
        printf("HB ERROR: No glyphs shaped for text: %s\n", text);
        return;   // ✅ DO NOT CONTINUE
    }

    int pen_x = x;

    for(int i = 0; i < shaped.count; i++) {

        FT_Load_Glyph(shaped.face, shaped.glyphs[i].glyph_id, FT_LOAD_RENDER);
        FT_GlyphSlot g = shaped.face->glyph;

        lv_img_dsc_t *img = lv_malloc(sizeof(lv_img_dsc_t));
        memset(img, 0, sizeof(lv_img_dsc_t));

        img->header.w = g->bitmap.width;
        img->header.h = g->bitmap.rows;
        img->header.cf = LV_COLOR_FORMAT_A8;
        img->data_size = g->bitmap.width * g->bitmap.rows;

        img->data = lv_malloc(img->data_size);
        memcpy((void *)img->data, g->bitmap.buffer, img->data_size);

        lv_obj_t *img_obj = lv_img_create(parent);
        lv_img_set_src(img_obj, img);
        lv_obj_set_pos(img_obj,
                       pen_x + shaped.glyphs[i].x_offset,
                       y - g->bitmap_top);

        pen_x += shaped.glyphs[i].x_advance;
    }

    hb_shape_free(&shaped);
}
