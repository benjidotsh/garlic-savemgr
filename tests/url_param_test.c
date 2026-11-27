#include <assert.h>
#include <string.h>

#include "url_param.h"

int main(void) {
    char v[256];

    assert(url_param_get("/api/import_usb_save?path=%2Fmnt%2Fusb1%2FPS5%2FSAVEDATA%2FGARLIC%2FPPSA08338%2Fsdimg_i30-slot2-game-autosave&uid=13b1ea42",
                         "path", v, sizeof(v)));
    assert(strcmp(v, "/mnt/usb1/PS5/SAVEDATA/GARLIC/PPSA08338/sdimg_i30-slot2-game-autosave") == 0);

    assert(url_param_get("/api/import_usb_save?uid=1&path=a%26b+c", "path", v, sizeof(v)));
    assert(strcmp(v, "a&b c") == 0);

    assert(!url_param_get("/api/import_usb_save?subpath=x&pathx=y", "path", v, sizeof(v)));
    assert(!url_param_get("/api/import_usb_save?idx=3", "path", v, sizeof(v)));
    assert(!url_param_get("/api/import_usb_save", "path", v, sizeof(v)));
    assert(!url_param_get("/api/path=x", "path", v, sizeof(v)));

    assert(url_param_get("/x?path=abcdef", "path", v, 4));
    assert(strcmp(v, "abc") == 0);
    return 0;
}
