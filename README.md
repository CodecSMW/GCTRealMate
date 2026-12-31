## GCTRealMate
A Gecko codeset assembler for Nintendo Wii titles, used primarily within the Super Smash Bros. Brawl community.

## Usage
To assemble a `.asm` file or `.txt` codeset into a `.GCT` file, either drag it onto the program executable, or pass its file path to the program as a command line argument.

### Command Line Arguments
Additionally, GCTRM accepts a handful of extra arguments to affect its output:
| Arg  | Description                                                                                                                           |
|-----:|---------------------------------------------------------------------------------------------------------------------------------------|
| `-l` | Creates a log listing the names of every code assembled into the generated `.GCT`.                                                    |
| `-q` | Skips the `Press enter to close.` prompt after program execution.                                                                     |
| `-t` | Produces a `codeset.txt` file, including each assembled code and its raw hex contents.                                                |
| `-*` | Inserts asterisks in front of each line of raw hex in the generated `codeset.txt` file.                                               |
| `-g` | Prints "RSBE01" at the top of the codeset.txt file, in order to provide a codeset that GCTconvert can use.                            |
| `-r` | Enables attempts to resolve incorrect capitalization in `.include` filepath arguments (Linux only).                                   |
| `-a`* | Enables converting absolute branch instructions (eg. `bla`, `ba`) into their relative counterparts. Requires supplying `-b` argument! |
| `-b`* | Reads in the following arg as the base address of the GCT. Required for short-branches (eg. `bl $80001234`) in `HOOK` codes.          |
| `-i`* | Ignores any arguments for the active codeset provided by the `.ini` file (if one exists). Does nothing when used within the .ini file.|

Importantly, notice that the `-b` argument needs to be explicitly provided a value in order to function! This is done using a colon (`:`), followed by the desired value, like seen here:
> -b:0x80566528

The boolean command line arguments can *also* have their values set explicitly in this way: providing `0` will turn an option off, while `1` will instead turn it on. This makes it possible to explicitly turn options off, like in the following example disabling implicit absolute branch conversions:
> -a:0

This can be useful when compiling multiple codeset files with different settings using a single invocation of the program. Note as well that, when compiling multiple codesets in a single run of the program, arguments which affect compilation output (marked in the above table with an asterisk (*)) are reset before moving from one compilation target to the next.

### Settings File (`.ini`)
GCTRM also allows the specification of default arguments for use with any given codeset file through the use of a settings `.ini` file. This file should use the same filename as the program's executable, but with the `.ini` extension (eg. `GCTRealMate.exe` will look for the settings file `GCTRealMate.ini`, `GCTRM.exe` will look for `GCTRM.ini`, etc). Specify entries within the file like so:
> RSBE01.txt : -a -b:0x80566528

Here, `RSBE01.txt` is the name of the file for which the specified arguments should apply, and the arguments following the colon are the arguments themselves. Multiple entries may be specified, like below:

> RSBE01.txt : -a -b:0x80566528  
> BOOST.txt : -a -b:0x80550010  
> NETPLAY.txt : -a -b:0x80566528  
> NETBOOST.txt : -a -b:0x80550010  

This file, when it exists, will be checked for arguments whenever the program is invoked *unless* the `-i` argument is specified on the command line!

Note, lastly, that settings provided on the command line directly are *always* applied after settings specified in an `.ini` file, and thus will always be honored over defaults in a settings file. Crucially, those defaults *are* still applied; their values can always be overridden however via the command line. This is another situation where explicitly specifying the values of relevant command line arguments can be helpful, or where the `-i` argument may be useful to prevent reading the `.ini` at all.
