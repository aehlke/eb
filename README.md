

# libeb - C Library for EB and EPWING Dictionary Formats

## Description
**libeb** is a low-level C library designed for reading, parsing, and managing **EB** and **EPWING** dictionary formats. Originally authored by Motoyuki Kasahara, it provides a comprehensive API for accessing electronic book data structures, including catalog parsing, subbook management, appendix handling, and binary/graphics conversion.

The library is widely used as a foundational component for dictionary software, particularly in the Japanese electronic book (EB) ecosystem. It supports both legacy EB and newer EPWING disc formats, with built-in thread safety and internationalization (NLS) support.

## Features
- **Format Support**: Full compatibility with both `EB_DISC_EB` and `EB_DISC_EPWING` dictionary structures
- **Appendix & Subbook Management**: Load catalogs, iterate subbooks, and manage current subbook states
- **Graphics Conversion**: Convert raw bitmap font data to XBM, XPM, and GIF formats
- **Data Parsing**: Utilities for reading BCD (Binary Coded Decimal) packed integers and other binary structures
- **Thread Safety**: Mutex-protected state management for multi-threaded environments (`ENABLE_PTHREAD`)
- **Internationalization**: Native support for gettext/NLS localization

## Installation
The library uses a standard Autoconf/Automake build system. To build and install from source:

```bash
# Configure the build (enable optional features via flags if needed)
./configure

# Compile the library
make

# Install system-wide (requires root)
sudo make install
```

**Compile-time Options:**
- `--enable-pthread`: Enable thread-safe operations (default on most systems)
- `--enable-nls`: Enable internationalization/localization support

## Usage
The library provides a C API that typically follows an initialize → bind → operate → finalize lifecycle.

### Minimal Example
```c
#include <stdio.h>
#include <eb/eb.h>
#include <eb/appendix.h>

int main(int argc, char *argv[]) {
    EB_Appendix appendix;
    EB_Error_Code rc;

    /* 1. Initialize the library environment */
    rc = eb_initialize_library();
    if (rc != EB_SUCCESS) {
        fprintf(stderr, "Library initialization failed\n");
        return 1;
    }

    /* 2. Initialize and bind an appendix to a dictionary path */
    eb_initialize_appendix(&appendix);
    rc = eb_bind_appendix(&appendix, "/path/to/your/dictionary");
    if (rc != EB_SUCCESS) {
        fprintf(stderr, "Failed to bind appendix\n");
        eb_finalize_library();
        return 1;
    }

    /* 3. Perform dictionary operations (e.g., load subbooks, read text, etc.) */
    /* Example: rc = eb_load_all_appendix_subbooks(&appendix); */

    /* 4. Cleanup */
    eb_finalize_appendix(&appendix);
    eb_finalize_library();

    return 0;
}
```

**Compile the example:**
```bash
gcc -I/usr/include/eb -leb example.c -o example
```

## License
This library is released under the **GNU General Public License (GPL) version 2 or later**. See the header comments in each source file for full copyright and licensing details.

## Notes
- This repository contains a subset of the full library source. Additional modules handle text encoding, keyword searching, position management, and stream I/O (`zio`).
- The API is designed for low-level integration. Higher-level dictionary clients typically wrap these functions for user-friendly interfaces.
- Original authorship and maintenance: Motoyuki Kasahara (© 1997–2001). This repository is a community mirror/fork (`aehlke/eb`).
