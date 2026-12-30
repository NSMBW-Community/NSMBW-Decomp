#!/usr/bin/env python3
# Project settings

import shutil
from pathlib import Path

#######################
# Project directories #
#######################

# Directory for decompiled code
SRCDIR = Path('source')

# Include directory
INCDIRS = [
    Path('include'),
    Path('include/lib'),
    Path('include/lib/MSL'),
    Path('include/lib/MSL/internal'),
    # Yuck. Fix this later...
    Path('include/lib/revolution/BTE/include'),
    Path('include/lib/revolution/BTE/stack/include'),
    Path('include/lib/revolution/BTE/stack/btm'),
    Path('include/lib/revolution/BTE/bta/include'),
    Path('include/lib/revolution/BTE/bta/sys'),
    Path('include/lib/revolution/BTE/gki/common'),
    Path('include/lib/revolution/BTE/gki/platform'),
]

# Slice directory
SLICEDIR = Path('slices')

# Build artifact directories
BUILDDIR = Path('bin')
BUILDDIR_COMPILED = Path(BUILDDIR, 'compiled')
BUILDDIR_SLICED = Path(BUILDDIR, 'sliced')
BUILDDIR_DECOMPCTX = Path(BUILDDIR, 'decompctx')

# Original binaries directory
ORIGDIR = Path('original')

# Compiler directory
COMPILERDIR = Path('compilers')

# Tool directory
TOOLDIR = Path('tools')

#########
# Files #
#########

# Codewarrior
CODEWARRIOR = Path(COMPILERDIR, 'Wii', '1.1')
CC = Path(CODEWARRIOR, 'mwcceppc.exe')
LD = Path(CODEWARRIOR, 'mwldeppc.exe')

# Tools and scripts
BUILD_DOL = Path(TOOLDIR, 'build_dol.py')
BUILD_REL = Path(TOOLDIR, 'build_rel.py')
CW_WRAPPER = Path(TOOLDIR, 'mwcceppc_wrapper.py')
GEN_LCF = Path(TOOLDIR, 'gen_lcf.py')
SLICE_DOL = Path(TOOLDIR, 'slice_dol.py')
SLICE_REL = Path(TOOLDIR, 'slice_rel.py')

# Relocation aliases
ALIAS_FILE = Path(SLICEDIR, 'alias_db.txt')

# Symbols
SYMBOL_FILE = Path(SLICEDIR, 'syms.txt')

# Ninja build script
NINJA_BUILD_FILE = Path('build.ninja')

# Compile command database
COMPILE_COMMAND_FILE: Path = Path('compile_commands.json')

# Windows wrapper for non-Windows OSes
WINDOWS_WRAPPER = 'wibo' if shutil.which('wibo') else 'wine'
