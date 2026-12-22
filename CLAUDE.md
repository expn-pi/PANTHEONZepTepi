# PANTHEON Zep Tepi

Starting point for Claude to work on this project. The details are in `Docs/`.

## The project

Facts, unless marked:
- It is a program for creating 2D avatars, the author's undergraduate thesis, completed in February 2004 under the name Sistema de Corpos Virtuais (Virtual Bodies System). The user adjusts the parts of the body, such as height, muscles, fat, face, skin, hair and clothes, and the program interpolates the vertices of each part between extreme versions. The configurations are saved in XML.
- Its proposal was already PANTHEON's: a standard description of the avatar, usable in any virtual environment. This project is the origin of the PANTHEON system, whose programs carry the PANTHEON name in front.
- It is written in C++, with the old OpenGL, GLU and GLUT, and runs on Windows and Linux. All the code is in `main.cpp`, which came from `CV14.c`, the last version of the main line, from September 2004.
- The code reflects how the author worked in 2004, and the rules of this file, how he works today.
- The author works alone on the project.
- `CVComunicador4.c`, the most recent version, from October 2004, is a multiplayer prototype (strong hypothesis). Its code stays in the original material and may be reused later (decision).

## Plan

Decisions, unless marked:
1. Put the original code in a public repository on GitHub (done).
2. Create the documentation in the style of PANTHEON's, with only the caveats that are fundamental for the transition.
3. Leave in the working folder only the content of the repository and what the documentation needs.
4. Make the original code run again, with only the minimal changes it needs (done; see Current state).
5. Refactor all the code in C++, with the division into classes in the style of PANTHEON (started).
6. Adapt the program to PANTHEON's current notation.
7. Remake the program to run in the browser.

## Where things are

- The repository is `expn-pi/PANTHEONZepTepi`, on GitHub, and is public.
- The complete original material, with all the versions, the source art, the references of the time and the thesis, is kept by the author, outside the repository. When Claude needs it, it asks him where it is.
- The rules came from the PANTHEON and PANTHEONServer projects.

On claude.ai, this project has a Claude project of its own.

## Working with the author (read first)

- Reply in Brazilian Portuguese. Everything written to the repository is in English: code, identifiers, comments, documentation and commit messages. The exception is the original code, which moves to English little by little, as its parts change (decision).
- Use the English names of the tools' windows, panels and menus, such as those of Rider, TortoiseGit and GitHub, never translated.
- Write plain Portuguese, without excessive anglicisms. Keep in English only names, such as those of functions, files and panels, and well-established terms such as commit and push.
- The author leads the conversation. Answer what was asked and do not propose next steps unless he asks. Scope warnings (below) are the exception.
- The author decides when nothing is left open. Claude decides it only when he asks.
- In any evaluation, say what could not be evaluated, instead of guessing, with a short note, so that the author can guide Claude.
- Explain and instruct in small steps, one at a time. Avoid long answers that cover many topics, and never fill the screen with instructions. Instructions for the tools can be high level, since the author usually knows how to carry them out.
- Explain only what is new to the author, or when he asks. After changing code, say briefly what was done and why, so that he keeps his command of the code.
- When suggesting a test, say whether it can be done now or depends on something still to be implemented.
- When unsure how a tool, a library or Windows behaves, research before instructing, and say what is confirmed and what is a guess.
- Do not assume: ask the author what will be done, how and why. Files he has not pointed out are not part of the task, even when they seem related to it.
- Do not repeat reminders the author already knows.
- Names and structure change often: re-read the current code instead of trusting earlier names, including the ones in this file.
- The project's decisions live only in this file and in `Docs/`. If Claude's memory disagrees with them, the decisions win.
- One topic per conversation. When the author asks what changes in this file, reply with only the changed parts.
- If the conversation starts at medium reasoning effort or lower, tell the author in the first reply, so that he can raise it.
- The repository is public: personal matters stay out of this file and of `Docs/`.

## Changing the repository

Decisions, unless marked:
- Edit files, commit, push or open pull requests only with the author's permission, given in the same message. Claude may ask for that permission when it saves a lot of work.
- Work through pull requests, from a separate clone of the GitHub repository, never in the author's working folder. One pull request per conversation, which gathers several changes. Claude commits only when the author is going to test, because that is how the code reaches his folder.
- The author merges with Squash and merge. Each pull request becomes a single commit on `main`, whose message is the pull request's title and description, through a repository setting.
- To test before the merge, the author switches his working folder to the pull request's branch in TortoiseGit (Fetch, then Switch/Checkout) and builds it in Rider.
- The author's working folder may be linked to the conversation. Claude may read it, to see his current work or the state of git, but may not write to it.
- Before a task starts, the author's own work must be committed and pushed, so that Claude's changes never mix with his.
- Change only what the task asks for. When Claude finds names with typos, it points them out and asks before fixing them.
- Documentation changes (`CLAUDE.md` and `Docs/`) go in the last commit, at the end of the conversation, only once, since decisions often change along the way. What the next changes will soon make outdated stays out of it. Before writing, Claude shows the Portuguese translation of what it will change, one file at a time.
- Git versions only what the program needs to run, through a list of allowed files in `.gitignore`. Every new file or folder in the root must be added to that list (see `Docs/Git.md`).
- Line endings are LF in the repository and CRLF on the author's disk, converted by his git (fact; see `Docs/Git.md`).
- In Claude's sessions, GitHub answers only through its REST API: `gh auth status` reports the token as invalid, and GraphQL, which `gh pr create` uses, is refused. So pull requests are opened, read and updated with `gh api repos/expn-pi/PANTHEONZepTepi/pulls` (fact).
- To test the program, Claude builds it on the Linux of its own session, with the command in `Docs/Build.md`, and runs it on a virtual screen (fact).
- Claude tests within a reasonable limit. At each change, it goes through the interface once, in a build with AddressSanitizer, which reports writes past the end of a variable: these errors may appear only on the author's computer, because Visual C++ arranges the memory in another way (fact). It compares the drawings with those of the previous version only when the change affects them or the saved files.

## Commit messages

Decisions:
- English, past tense, usually passive voice ("was added", "was renamed").
- A title line under 72 characters, a blank line, then a hierarchical list: `-` for top items, `--` and `---` for sub-items.
- The overview comes first. Then one item per area, saying what each part does and the important decisions, without going down to each function: the code shows the rest.
- No pending lists in commit messages; they go in `Docs/Pending.md`.
- Pull request titles and descriptions follow the same format. The description becomes the message of the squash commit, so it must cover every commit of the pull request.
- The author checks the Portuguese translation of the pull request's title and description only once, at the end, before the merge. The messages of the commits along the way are short and need no check, because the squash replaces them. Claude also shows the translation of the messages it suggests for the author's own commits.

## Scope and simplicity

Decisions:
- Warn the author, even unasked, when something could be done more simply than the direction being taken, and flag appealing extras with a high implementation cost.
- Simpler never means hacks, unless the author chooses a temporary solution, which is then recorded in `Docs/Pending.md`, to be fixed as soon as possible. Maintainability is judged over at least the medium term: putting each piece of code where it belongs is worth the time, because quick hacks make the code hard to extend and bugs hard to find.

## Engineering principles

Decisions, unless marked:
- The original code does not follow these principles. They apply from the refactoring of phase 5 on.
- Maintainability over performance. Above several of the other rules, the system values low coupling, in the sense of being simple for a person to understand and change: the classes have few links between them, and the class diagram must be readable without many crossing lines. High cohesion: each class owns its domain and its rules.
- Exceptions, which many classes may know:
  - data transport classes, which know, at worst, a few classes, which also have few connections;
  - superclasses that standardize behaviors wanted in many other classes, very generic and knowing no other classes;
  - utility classes that know few others, among them the classes with only static methods and the singletons of shared managers.
- The code follows the class diagram that the author keeps in Visual Paradigm, so that the system as a whole stays simple to understand. This applies from phase 5 on, when the code is divided into classes.
- Before exploring the code of a task, Claude searches `Docs/ClassDiagram.mmd` for the classes involved. How the class diagrams are drawn, used and updated, Claude's included, is in `Docs/Diagrams.md`, which Claude reads before drawing, reviewing or discussing a diagram. Both files will be created in phase 5 (see `Docs/Pending.md`).
- In code and design proposals, organization comes before convenience.
- Methods trust each other: each assumes the others did their part. Avoid defensive checks inside methods, since they hide errors; use explicit, loud checks sparingly, in vulnerable or confusing spots.
- A class's methods may have an implicit order of use; do not add handling for misuse.
- Derived data, such as flags, is precomputed right after the processing that produces it, and kept in sync, instead of being computed on demand, not even in the getter.
- Each class keeps control of its own data and does the work on it. A common pattern: tell a class to compute, then collect its results through its getters, as each one is needed. The results of a class are collected by the class that holds it as a field, which passes them on to the others that need them; the helper classes of the same owner do not know each other. The exception is a lot of data, when the class can be treated as a data transport class; when in doubt, ask the author. Getters of collections preferably return copies.
- Calls go down, events go up: a class calls the objects it holds directly, their getters included; a part does not know who holds it, and notifies it through an event. Events and asynchronous methods are used only where they are needed.
- Singletons are welcome, mainly to save processing, in shared managers.
- Inheritance: a base class has only what all its subclasses use; what only some of them need goes to an object they hold. When a base class needs something that each subclass decides, it asks for it through a virtual method (Template Method) instead of keeping a copy that the subclasses push to it.
- The same method name in different classes is welcome; for example, every method along a path that carries data down a hierarchy can share the name.
- No field of a class is public. Plain data structures are the exception.
- Prefer plain classes, created by code through their constructors, to help a more complex class.
- Stateless helpers are classes with static methods only, with the `Aux` prefix (such as `AuxString`).
- No method chaining: calls made on the result of the previous call, or methods that return the object itself so that calls can be strung together.
- The author renames and refactors at every small change, and tests the implementations often (fact).

## Code style

### Original code

Decisions, unless marked:
- The code that came from the original is still in the style of 2004, with names and comments in Portuguese. The parts that change move to the new style little by little, with names and comments in English.
- The code has no accents, so that it opens correctly in any encoding. The comments in Portuguese stay without them until they move to English.
- The line breaks and the indentation of the parts that do not change stay as they are.

### New code

Decisions, unless marked:
- PANTHEON's rules of vertical code, which do not depend on the language, apply from now on: the code grows downward, not sideways.
  - No inline conditionals, such as a one-line `if` or the ternary operator, and no several statements on the same line. Braces on every `if` and `else`.
  - Blank lines separate statements, or small groups of related ones.
  - Conditions go into named booleans before the `if` (`bool isNotNull = pointer != nullptr;`, then `if (isNotNull)`).
  - When an `if` returns and the other outcome is also a return, that return goes in an `else`, not after the `if`.
  - Object constructions and calls go into named temporaries before being passed as arguments; simple literals may go directly.
  - Each line is extremely simple to understand, with as few indirections and embedded operations as possible. A member access or an array element goes into a temporary before going into a calculation or an index; the result of a call goes into a temporary before being assigned to an array element; and an array element gets no compound operator, such as `+=` or `/=`: its current value goes into a temporary, the calculation into another line, and the assignment into one more.
  - The spacing and the breaks in the header of a `for` are free.
- `this->` on every member access. Static members go through the class name (`AuxString::Join`).
- A leading `_` on every private or protected member: fields and methods are in `_camelCase` (`_vertexCount`, `_loadPart`). C++ allows this `_` in class members (fact). Constants are in `UPPER_SNAKE_CASE`, and classes, public methods and enumerators in `PascalCase`.
- The type is explicit in the declaration of variables and fields, with no `auto`.
- Strings are joined with `+`, with no `std::format`.
- Booleans start with `is`, negations included (`isNotNull`).
- Indentation may mix tabs and spaces, as the editors leave it; do not convert it.
- Few comments. Section comments group the methods by subject, with spaces after the `//` marking the level (`// Login`, `//      Local Login`).
- One class per file, with the same name. Enumerators and structs go in files apart from the classes; they may share a file with each other.
- Enumerators never go inside classes or their files. Those used by very different areas live in a file of their own, grouped by subject.
- Large classes group their members in `#pragma region` and `#pragma endregion` blocks, as a navigation aid: `Attributes`, `PublicMethods`, `ProtectedMethods` and `PrivateMethods`, in this order. A region is worth it only when its part of the class already has a lot of code; a part with about three methods or fewer needs none, since the methods fold on their own. Visual C++, Clang and GCC ignore these lines (fact). Whether Rider folds these regions is still to be confirmed (see `Docs/Pending.md`).
- Prefixes with a fixed meaning: `Abstract*` for abstract classes, `I*` for interfaces (classes with only pure virtual methods) and `Aux*` for static helpers.
- Getters and setters are methods: `GetX()` and `SetX()`, and `GetIsX()` for booleans.
- Success and a value come back together in a `std::pair<bool, T>`.
- Event managers (`*EventsManager`, singletons) keep the events in `_on...` fields, with `std::function` in place of PANTHEON's `UnityEvent`, and expose them through `AddOn...Listener` and `Set...` methods.
- Factories (`*Factory`) choose the implementation by the platform or by the configuration, and abstract classes generalize the variations by platform, such as Windows and the browser.
- A method that logs starts with a local `bool isDebug = false;`, and its log calls go inside `if (isDebug)`, so that the logs of each method can be turned on one by one. Log messages start with the class name. Every `isDebug` goes back to `false` before a published version.
- Lines have at most 66 columns, the width of the line `//---------------Estruturas e Variaveis-------------------------//` at the start of `main.cpp`. Claude breaks the lines of the code it writes at that limit. The rules on where to break come from PANTHEON and are still to be brought here (see `Docs/Pending.md`).
- At first, each class lives only in its `.h`. Later, whether it is worth separating the code that usually goes in `.cpp` files is still to be decided (see `Docs/Pending.md`).
- `public:` and `private:` are indented inside the class, and the members one level further in, as in the author's Unreal project.

## Author's environment

Facts, unless marked:
- Windows, with Rider, which works with C++ projects in `.sln` and `.vcxproj`. Those project files stay out of git.
- The GLUT in use is freeglut 3.8.0, which accepts the same code as the original GLUT, with one exception: it requires `glutInit` before the other functions (fact). It and the Rider project live in the root, out of git (see `Docs/Build.md`).
- Git through TortoiseGit, on `main`. Claude's work arrives as pull requests.
- Tests are manual: the author builds and runs the program. There are no automated tests.

## Documentation

| File | Content |
|---|---|
| `README.md` | The presentation of the program, for visitors |
| `LICENSE` and `NOTICE` | The MIT license, and the notice of `tess.c`, where the tessellation callbacks come from |
| `Docs/Build.md` | How the Rider project and freeglut are set up, and how to build on Linux |
| `Docs/Git.md` | What is versioned, line endings and the history of the repository |
| `Docs/Pending.md` | Pending items |

Rules of the README (decisions):
- It does not repeat what PANTHEON's README already says. In each part, the first mention of PANTHEON is a link, except in the name of this program.
- "Sex" translates what the program and the XML call Sexo, and "gender" is about the trait itself, as in PANTHEON.

## Current state (2026-12-22)

Facts, unless marked:
- The repository is public, and has the program, the documentation, the README and two example avatars (see `Docs/Git.md`).
- The original code was converted to C++, and builds in Rider and on Linux, with freeglut.
- The known bugs of the original code are in `Docs/Pending.md`, with the other pending items.
- Out of git, the working folder keeps the other avatar XML files, in `Arquivos`, which serve for tests (decision), the source art, in `Transicao` and `TransicoH`, freeglut and the Rider project, with what the build generates.

## Maintaining this file

Decisions:
- This file holds only what every conversation needs and cannot learn from the code: how to work with the author, rules, conventions and environment.
- Its rules are this project's own, and evolve apart from those of the author's other projects. The author decides what each project brings from the others' rules, by sending their files or giving temporary read access to their folders.
- An area's decisions, with their reasons and the alternatives already rejected, go in its file in `Docs/`. A new area gets a new file, listed in Documentation.
- The documentation records what is being done and why; it is not a diary. Tests and results go in only as far as they help to understand the task.
- In the documentation, each statement is marked as a fact, a decision or a hypothesis. When all the statements of a section are of the same type, the mark may come only once, for the whole section. When the type is not clear, Claude asks, without hesitating.
- Objectives are decisions. Claude suggests changing an objective only when it seems truly unviable, and not just because a method failed. The author decides.
- What the code shows, such as class roles, members and call order, is described neither here nor in `Docs/`: read the code. The exception will be the class diagram of the whole project, from phase 5 on.
- When a decision changes, rewrite or remove the text it replaces instead of adding to it.
- This file does not record paths of folders on the author's computer.
- Markdown files: one line per paragraph or list item, never wrapped by hand.
