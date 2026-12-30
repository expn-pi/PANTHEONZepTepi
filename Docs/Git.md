# Git

## Repository

Facts, unless marked:
- The repository is on GitHub, as `expn-pi/PANTHEONZepTepi`, on the `main` branch. It is public (decision).
- The author uses TortoiseGit for everything. Claude's work arrives as pull requests or directly in the author's folder, as he chooses (see `CLAUDE.md`, Changing the repository).
- The first commit, `0081c53`, has as its author date the date of `CV14.c`, to record the age of the code, and as its commit date that of the push (decision).

## What is versioned

Decisions, unless marked:
- `.gitignore` ignores everything in the root and allows only a list: `.gitignore` itself, `README.md`, `LICENSE`, `NOTICE`, `CLAUDE.md`, the `Docs`, `src`, `Homem` and `Mulher` folders and, in `Arquivos`, only `0.xml` and `expn.xml`, the example avatars of the README. Every new file or folder in the root must be added to that list, because whatever is not on it is invisible in TortoiseGit.
- The `Homem` and `Mulher` folders have only the 324 `.ASE` files that the program loads (fact). The 13 that it does not load were deleted on 2026-12-19: the two `CabecaExemplo`, the woman's `Cenario` and `Interface`, and a version of the breasts with two variables. They are still in the original material (see `CLAUDE.md`, Where things are).
- The notice of `tess.c` is in `NOTICE`, and not in `LICENSE`, so that GitHub recognizes the MIT license.
- Out of git, only in the working folder:
  - the other avatar XML files, in `Arquivos`, which serve for tests;
  - the source art, in `Transicao` and `TransicoH`: `.ai` files exported from CorelDRAW, which the program does not read;
  - the author's draft of some classes, in `src - Copia` (see `Docs/Pending.md`, item 10);
  - the freeglut package, in `freeglut`;
  - the Rider project and everything the build generates;
  - the files that Windows creates inside folders, such as `Thumbs.db` and `desktop.ini`.

## Line endings and encoding

Facts:
- In the repository, text files have LF. On the author's disk they have CRLF, because his git converts them automatically, which indicates `core.autocrlf=true` in the configuration of his git itself.
- Claude's clone receives the files with LF and writes new files with LF too. On the author's disk, his git converts them to CRLF.
- In the author's folder, Claude writes the files with CRLF, like the ones already there (decision).
- The code and the names of the files it opens have no accents (decision). This way, the code opens correctly in any encoding, and the files are found on Windows and on Linux.

## Commits through TortoiseGit

- In the commit dialog, new files appear as "unversioned" and usually come unchecked. Check that they are checked (fact).
