# EB Library

EB Library is a C library for accessing CD-ROM books in EB, EBG, EBXA,
EBXA-C, S-EBXA and EPWING formats on Unix-derived systems. This repository
contains the library and the ebinfo, ebfont, ebappendix, ebrefile and ebzip tools.
Dictionary contents are separate inputs and are not supplied by this project.

## Build

See INSTALL for prerequisites, platform notes and the complete build instructions.
A typical installation into a user-owned prefix is:

    ./configure --prefix="$HOME/.local"
    make
    make install

Use ./configure --help to inspect supported options. Pthread support is optional
and is disabled by default; request it with --enable-pthread when required.
NLS support is configured through the supplied gettext/Autoconf setup.

## C API lifecycle

Initialize the library, initialize each book or appendix object, bind it to a
real dictionary path, and finalize both the objects and the library on all paths.
For example, bind an appendix directory supplied on the command line:

    #include <stdio.h>
    #include <eb/eb.h>
    #include <eb/appendix.h>
    #include <eb/error.h>

    int main(int argc, char **argv) {
        EB_Appendix appendix;
        EB_Error_Code status;
        int result = 1;
        if (argc != 2) {
            fprintf(stderr, "Usage: %s APPENDIX_DIRECTORY\n", argv[0]);
            return 2;
        }
        status = eb_initialize_library();
        if (status != EB_SUCCESS) return 1;
        eb_initialize_appendix(&appendix);
        status = eb_bind_appendix(&appendix, argv[1]);
        if (status == EB_SUCCESS) result = 0;
        else fprintf(stderr, "Cannot bind appendix: %s\n", eb_error_message(status));
        eb_finalize_appendix(&appendix);
        eb_finalize_library();
        return result;
    }

Compile after installing the library, with the include prefix (not its eb
subdirectory) and the library after the source/object:

    cc example.c -o example -I"$HOME/.local/include" -L"$HOME/.local/lib" -leb

The runtime loader must also be able to locate the installed shared library;
follow your platform's loader configuration. An appendix is optional dictionary
metadata; binding an appendix is not an example of searching a book's text.
See the headers in eb/ and the existing tool sources for their respective APIs.

## License and source documentation

EB Library is GPL version 2 or later; see COPYING, README and the source headers.
README-ja and INSTALL-ja contain the original Japanese documentation. NEWS and
ChangeLog describe releases. The original library author is Motoyuki Kasahara;
see AUTHORS and source headers for full contributor and copyright details.

README overview proposed by webbrain-one in aehlke/eb#1, reconciled with the
actual configure defaults, installed header layout and complete object cleanup.
