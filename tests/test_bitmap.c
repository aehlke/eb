/* Exercise public font-size functions and output capacities against the built EB.
 * This regression uses the same headers/library as the Python wrapper gate.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <eb/eb.h>
#include <eb/error.h>
#include <eb/font.h>

typedef EB_Error_Code (*size_function)(EB_Font_Code, size_t *);
typedef void (*convert_function)(const char *, int, int, char *, size_t *);

int main(void)
{
    const EB_Font_Code fonts[] = {EB_FONT_16, EB_FONT_24, EB_FONT_30, EB_FONT_48};
    const int heights[] = {16, 24, 30, 48};
    const int widths[2][4] = {{8, 16, 16, 24}, {16, 24, 32, 48}};
    size_function sizes[2][3] = {
        {eb_narrow_font_xbm_size, eb_narrow_font_xpm_size, eb_narrow_font_gif_size},
        {eb_wide_font_xbm_size, eb_wide_font_xpm_size, eb_wide_font_gif_size}
    };
    convert_function convert[] = {eb_bitmap_to_xbm, eb_bitmap_to_xpm, eb_bitmap_to_gif};
    char bitmap[EB_SIZE_WIDE_FONT_48];
    unsigned char *output;
    size_t capacity, length, i;
    int width, form, font, count = 0, result = 1;

    if (eb_initialize_library() != EB_SUCCESS) return 1;
    memset(bitmap, 0x96, sizeof(bitmap));
    for (width = 0; width < 2; width++) {
        for (form = 0; form < 3; form++) {
            for (font = 0; font < 4; font++) {
                if (sizes[width][form](fonts[font], &capacity) != EB_SUCCESS) {
                    fprintf(stderr, "font size query failed: %d/%d/%d\n", width, form, font);
                    goto done;
                }
                output = (unsigned char *)malloc(capacity + 16);
                if (output == NULL) goto done;
                memset(output, 0xa5, capacity + 16);
                convert[form](bitmap, widths[width][font], heights[font], (char *)output, &length);
                if (length != capacity) {
                    fprintf(stderr, "capacity mismatch: %d/%d/%d: %lu != %lu\n",
                        width, form, font, (unsigned long)length, (unsigned long)capacity);
                    free(output);
                    goto done;
                }
                for (i = capacity; i < capacity + 16; i++) {
                    if (output[i] != 0xa5) {
                        fprintf(stderr, "image conversion crossed its declared capacity\n");
                        free(output);
                        goto done;
                    }
                }
                free(output);
                count++;
            }
        }
    }
    printf("bitmap capacities: %d cases passed\n", count);
    result = 0;
done:
    eb_finalize_library();
    return result;
}
