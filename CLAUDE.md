# PANTHEON Zep Tepi

Starting point for Claude to work on this project. The details are in `Docs/`.

## The project

Facts, unless marked:
- It is a program for creating 2D avatars, the author's undergraduate thesis, completed in February 2004 under the name Sistema de Corpos Virtuais (Virtual Bodies System). The user adjusts the parts of the body, such as height, muscles, fat, face, skin, hair and clothes, and the program interpolates the vertices of each part between extreme versions. The configurations are saved in XML.
- Its proposal was already PANTHEON's: a standard description of the avatar, usable in any virtual environment. This project is the origin of the PANTHEON system, whose programs carry the PANTHEON name in front.
- It is written in C++, with the old OpenGL, GLU and GLUT, and runs on Windows and Linux. The code is in `src/`. `main.cpp` came from `CV14.c`, the last version of the main line, from September 2004, and was divided into classes.
- The code that came from the original reflects how the author worked in 2004, and most of it is now in `AvatarDrawing` and in `AuxAvatarFile`. The other classes and the rules of this file reflect how he works today.
- The author works alone on the project.
- `CVComunicador4.c`, the most recent version, from October 2004, is a multiplayer prototype (strong hypothesis). Its code stays in the original material and may be reused later (decision).

## Plan

Decisions, unless marked:
1. Put the original code in a public repository on GitHub (done).
2. Create the documentation in the style of the author's current projects, with only the caveats that are fundamental for the transition.
3. Leave in the working folder only the content of the repository and what the documentation needs.
4. Make the original code run again, with only the minimal changes it needs (done; see Current state).
5. Refactor all the code in C++, with the division into classes in the style of the author's current projects (in progress).
   - The first goal was to empty `main.cpp`, which now has only the window, the mouse and the keyboard (done). In the end there should be almost no structs: each class keeps its own data, and there are many classes, with low coupling and a lot of reuse.
   - In this phase, speed comes before finish. First the code goes to a class related to what it does, and the improvements come later.
   - Global data does not go to a file of global data: each piece moves to the class it belongs to.
   - The stages, from the easiest to the hardest:
     1. Drawing of the scenery (done).
     2. Auxiliary drawing functions (done).
     3. Strings (done).
     4. Interface components and tabs (done).
     5. Reading and writing of the files (moved to `AuxAvatarFile` without being organized, because the code will be written again in the notation's format).
     6. Functions and data of the colors (done; keeping the current colors and painting the polygons with them goes with stage 7).
     7. Functions and data of the polygons.
     8. Classes that manage sets of related polygons.
     9. Classes that manage the representations of the avatar.
   - The code of stages 7, 8 and 9 was gathered in `AvatarDrawing`, and these stages are the ones that divide it.
6. Adapt the program to PANTHEON's current notation (see `Docs/Pending.md`, item 19).
7. Remake the program to run in the browser.

## Where things are

- The repository is `expn-pi/PANTHEONZepTepi`, on GitHub, and is public.
- The complete original material, with all the versions, the source art, the references of the time and the thesis, is kept by the author, outside the repository. When Claude needs it, it asks him where it is.
- The rules came from the author's other projects, and several of those about C++ came from ThisIsLogic, his game in Unreal.

On claude.ai, this project has a Claude project of its own.

## PANTHEON, the reference

Decisions:
- PANTHEON is the system that this program is part of. In it, each character is described in a portable notation, which any program can read and show in its own style. The presentation, the list of programs and the notation (`Docs/Notation.md`) are in the repository `expn-pi/PANTHEON`.
- The other programs of the system are not mentioned here, because this program only needs to know the notation.
- The notation is a reference about real people, and each program does something similar. What is different in this program is documented here, saying what it differs in and why.
- Claude does not change the documentation of other projects.
- A note to PANTHEON is worth it only when there are signs that the reference is wrong, such as a source about real people, or when there is a clear mistake, such as a typo. Something not looking good in this program is not enough.

## Working with the author (read first)

- Reply in Brazilian Portuguese. Everything written to the repository is in English: code, identifiers, comments, documentation and commit messages. The exception is the original code, which moves to English little by little, as its parts change (decision).
- Use the English names of the tools' windows, panels and menus, such as those of Rider, TortoiseGit and GitHub, never translated.
- Write plain Portuguese, without excessive anglicisms. Keep in English only names, such as those of functions, files and panels, and well-established terms such as commit and push.
- The author leads the conversation. Answer what was asked and do not propose next steps unless he asks. Scope warnings (below) are the exception.
- The author decides when nothing is left open. Claude decides it only when he asks.
- In any evaluation, say what could not be evaluated, instead of guessing, with a short note, so that the author can guide Claude.
- Explain and instruct in small steps, one at a time. Avoid long answers that cover many topics, and never fill the screen with instructions. Instructions for the tools can be high level, since the author usually knows how to carry them out.
- Explain only what is new to the author, or when he asks. After changing code, say briefly what was done and why, so that he keeps his command of the code.
- When new code uses a C++ feature that the author does not know, Claude explains it on delivery, comparing it with C# and with a short example.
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
- There are two ways of working, and the author chooses at the start of the conversation:
  - **Pull request**, the default when he does not say anything. Claude works in a separate clone of the GitHub repository, with one pull request per conversation, which gathers several changes, and commits only when the author is going to test, because that is how the code reaches his folder. It suits the parts that already have a model to follow.
  - **In the author's folder**, only when he asks. Claude changes the files directly there, without committing. The author tests, changes whatever he wants along the way and makes the commits. It suits the parts that do not have a model yet.
- In the author's folder, each step is discussed first: Claude describes what it will do, the author gives his opinion, and only then does Claude make the change. The next step starts when the author says that the previous one is over, without Claude asking.
- If doubts remain, Claude decides on its own only when the author tells it to proceed as it considers most suitable.
- Before changing a file in the author's folder, Claude reads it as it is at that moment, because the author may have changed it.
- The author merges with Squash and merge. Each pull request becomes a single commit on `main`, whose message is the pull request's title and description, through a repository setting.
- To test before the merge, the author switches his working folder to the pull request's branch in TortoiseGit (Fetch, then Switch/Checkout) and builds it in Rider.
- The author's working folder may be linked to the conversation. Claude may read it, to see his current work or the state of git, but writes to it only when he chooses that way of working.
- In a pull request, the author's own work must be committed and pushed before the task starts, so that it does not mix with Claude's.
- Change only what the task asks for. When Claude finds names with typos, it points them out and asks before fixing them.
- Documentation changes (`CLAUDE.md` and `Docs/`) go in the last commit, at the end of the conversation, only once, since decisions often change along the way. What the next changes will soon make outdated stays out of it. Before writing, Claude shows the Portuguese translation of what it will change, one file at a time.
- Git versions only what the program needs to run, through a list of allowed files in `.gitignore`. Every new file or folder in the root must be added to that list (see `Docs/Git.md`).
- Line endings are LF in the repository and CRLF on the author's disk, converted by his git (fact; see `Docs/Git.md`).
- In Claude's sessions, GitHub answers only through its REST API: `gh auth status` reports the token as invalid, and GraphQL, which `gh pr create` uses, is refused. So pull requests are opened, read and updated with `gh api repos/expn-pi/PANTHEONZepTepi/pulls` (fact).
- Claude does not waste tokens: it reads only what the task asks for, and does not make surveys that the author did not ask for.
- Claude does not build, run or test anything, scripts that draw or simulate included, unless the author asks. When it thinks that a test is worth it, it says so and waits.
- The exception is the pull request: before the push, Claude builds the program once, only to confirm that it builds, with the command in `Docs/Build.md`.
- When the author asks for a test, it is made in Claude's own session, with as few runs as possible, and nothing changes in the author's folder.
- Claude warns the author when a step is going to take long.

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
- For new code, the model is the classes in `src/Components/` and `src/Input/`, never the code that came from the original. Claude tends to keep the style of the code it is changing, and here the goal is precisely to leave that style behind.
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
- The data and the work on it stay together. The alternative of a struct with the data and a class without data that works on it was rejected. A polygon, for example, keeps its vertices and its color, and draws itself.
- A value goes from one class to another through a getter, a setter or an event, never through a pointer to the other's data.
- A class calls the objects it holds directly. A part does not know who holds it, and only answers when asked. For now, the program does not use events.
- Singletons are welcome, mainly to save processing, in shared managers.
- Inheritance: a base class has only what all its subclasses use; what only some of them need goes to an object they hold. When a base class needs something that each subclass decides, it asks for it through a virtual method (Template Method) instead of keeping a copy that the subclasses push to it.
- The same method name in different classes is welcome; for example, every method along a path that carries data down a hierarchy can share the name.
- No field of a class is public. Plain data structures are the exception.
- Prefer plain classes, created by code through their constructors, to help a more complex class.
- Stateless helpers are classes with static methods only, with the `Aux` prefix (such as `AuxString`).
- No method chaining: calls made on the result of the previous call, or methods that return the object itself so that calls can be strung together.
- The author renames and refactors at every small change, and tests the implementations often (fact).

### The avatar

Decisions, unless marked:
- `Avatar` is the description of the avatar. It keeps only the values, as the notation does, and goes from one class to another as a copy.
- `AvatarDrawing` is how this program shows the avatar, with the polygons and the colors. In the browser version, the drawing changes, and `Avatar` can stay the same.
- The drawing does not follow the avatar by itself: whoever changes the avatar calls `Update` (fact).
- When a file is opened, what is not in it, such as the baldness, stays as it was.

### Interface components

Decisions, unless marked:
- Each component inherits from `BaseComponent`, which tests whether an area was clicked.
- It keeps its own position, size, text and value, and draws itself.
- When a component has a value, the component is what keeps it, and whoever uses the component reads the value through a getter. If the value can also change from outside, as when a file is opened, the component has a setter.
- The names and the types depend on each component. `Toggle`, for example, has `GetIsOn` and `SetIsOn`. `TextField` can only be read, with `GetText`. `Button` keeps no value, and only says whether it was clicked.
- A group of components is kept by one class, as `TabsSelector` does with the tabs.
- Each tab that changes the avatar is a class that inherits from `InterpolationTab`, and only creates its groups of components. The model is `HairTab`.
- `FileTab` is the exception among the tabs: it receives the current avatar and returns the one that was opened.
- The position and the size should move to `BaseComponent`, and its methods should stop being static (hypothesis). The doubt is in the components with more than one click area, such as `Toggle`.

### Commands

Decisions, unless marked:
- What the user changes in a component reaches the avatar through a command, `InterpolationCommand`: a path, which is a list of names, and a value.
- The command goes up as the return of `Run`, and each part puts its own name at the front. When a file is opened, it goes down through the `SetInterpolation` methods, and each part checks and removes its own name.
- Each part knows only its own name, which comes from PANTHEON's notation. The component with the complete path was rejected, because the notation is going to change, and this way each name changes in only one place.
- The path has the name of the group and the name of the component, such as `Mouth` and `Size`. The tab is not in it, because it divides the screen, and not the notation.
- The names in the paths are provisional until the program adopts the notation.
- Events were not needed, because whoever keeps a component already calls it at each drawing (fact). Changing to them in the future is still open.

## Code style

### Original code

Decisions, unless marked:
- The code that came from the original is still in the style of 2004, with names and comments in Portuguese. The parts that change move to the new style little by little, with names and comments in English.
- The code has no accents, so that it opens correctly in any encoding. The comments in Portuguese stay without them until they move to English.
- The line breaks and the indentation of the parts that do not change stay as they are.

### New code

Decisions, unless marked:
- The rules of vertical code, which do not depend on the language, apply from now on: the code grows downward, not sideways.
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
- Large classes group their members in `#pragma region` and `#pragma endregion` blocks, as a navigation aid: `Attributes`, `PublicMethods`, `ProtectedMethods` and `PrivateMethods`, in this order. A region is worth it only when its part of the class already has a lot of code; a part with about three methods or fewer needs none, since the methods fold on their own. Rider folds these regions, and Visual C++, Clang and GCC ignore the lines (fact).
- Prefixes with a fixed meaning: `Abstract*` for abstract classes, `I*` for interfaces (classes with only pure virtual methods) and `Aux*` for static helpers.
- Getters and setters are methods: `GetX()` and `SetX()`, and `GetIsX()` for booleans.
- Factories (`*Factory`) choose the implementation by the platform or by the configuration, and abstract classes generalize the variations by platform, such as Windows and the browser.
- A method that logs starts with a local `bool isDebug = false;`, and its log calls go inside `if (isDebug)`, so that the logs of each method can be turned on one by one. Log messages start with the class name. Every `isDebug` goes back to `false` before a published version.
- At first, each class lives only in its `.h`. Later, whether it is worth separating the code that usually goes in `.cpp` files is still to be decided (see `Docs/Pending.md`).
- `public:` and `private:` are indented inside the class, and the members one level further in, as in the author's Unreal project.

#### Line breaks

Decisions:
- Lines have at most 66 columns. Each tab counts as 4, and the parameter names that Rider shows inside the calls also count. Method declarations go up to 59.
- When a line does not fit, it breaks as early as possible: after the `=`, after the `->`, the `.` or the `::`, and after the `(`, in this order, until the rest fits. It never breaks after `this->` or `std::`.
- The arguments are grouped, as many as fit on each line.
- In the declaration of a method or a variable, the break may come after the type when it is complex, such as `std::optional<InterpolationCommand>`. In a method with such a type, it is the first break, before any in the parameters. With simple types, only if it helps to keep the last line together. With `void`, never.
- The `{`, the `}` and the `)` that closes a broken call stay alone on the line.
- Claude does not join lines that the author broke.

#### Format and names

Decisions:
- The `*` and the `&` stay next to the type, as in: `float* position`.
- An object is created with the equals sign, as in: `Tab tab = Tab(x, y, name);`
- The name of a coordinate ends with the axis, separated by a `_`, as in: `mouse_x` and `tab_y`. It is an exception to `camelCase`.
- An empty constructor stays on a single line, with `{}`.
- Comments go on a line of their own, above the code. The lines that continue a comment are indented after the `//`.
- Includes come in groups separated by a blank line and, in each group, from the shortest to the longest.

#### C++ pitfalls

Decisions, unless marked:
- The language is C++20.
- An object is copied when it is passed, assigned or gone through in a loop, and not referenced as in C# (fact). When the original is going to change, or when something keeps its address, `&` is needed, as in: `Tab& tab`.
- A list of the base class keeps only the base part of each object (fact). To keep objects of derived classes, such as the tabs, `std::shared_ptr` is used.
- A method never returns the address of a local variable.
- An object does not keep pointers to its own fields. In a copy, they would still point to the original.
- An object over 1 MB does not fit in the default stack of Windows (fact). A class with an array of that size forbids its own copies, with `= delete`.
- A subclass does not repeat the name of a method of the base class, except to override it. C++ hides the base's method, almost always without a warning (fact).
- A local variable gets an initial value only if some path of the code can read it before it is assigned.
- A method that may have no result returns a `std::optional<T>`.

## Gender, instead of sex

Decisions, unless marked:
- The trait that the original program calls Sexo is now called gender, as in PANTHEON's notation. The change is made little by little, in the whole project. The code and the files of version 0.2 already use the new name (fact). The old one is only in the files of version 0.1, which the program still reads, and which get the new name when they are saved again (fact).
- Claude continues this change whenever it is opportune, such as when a task touches a part that has the old name, and helps the author to change the XML files.
- The documentation always says gender. The only exception is data that still has the old name: the text uses the name it has at the moment, and makes clear that it will be migrated, as in: the `sexo` attribute, which will be renamed.

## Author's environment

Facts, unless marked:
- Windows, with Rider, which works with C++ projects in `.sln` and `.vcxproj`. Those project files stay out of git.
- The GLUT in use is freeglut 3.8.0, which accepts the same code as the original GLUT, with one exception: it requires `glutInit` before the other functions (fact). It and the Rider project live in the root, out of git (see `Docs/Build.md`).
- Git through TortoiseGit, on `main`.
- Tests are manual: the author builds and runs the program. There are no automated tests.

## Documentation

| File | Content |
|---|---|
| `README.md` | The presentation of the program, for visitors |
| `LICENSE` and `NOTICE` | The MIT license, and the notice of `tess.c`, where the tessellation callbacks come from |
| `Docs/Appearance.md` | The colors and the outlines: what was decided, why, and what differs from PANTHEON's notation |
| `Docs/Build.md` | How the Rider project and freeglut are set up, and how to build on Linux |
| `Docs/Git.md` | What is versioned, and line endings |
| `Docs/Pending.md` | Pending items |

Rules of the README (decisions):
- It does not repeat what PANTHEON's README already says. In each part, the first mention of PANTHEON is a link, except in the name of this program.

## Current state (2026-12-30)

Facts, unless marked:
- The repository is public, and has the program, the documentation, the README and two example avatars (see `Docs/Git.md`).
- The original code was converted to C++ and divided into classes. What is missing is dividing `AvatarDrawing`, in stages 7 to 9 of phase 5 (see Plan).
- The program saves the files in version 0.2, with the gender as a number and the colors as melanin and hue. It still opens those of version 0.1, from before the files had a version.
- PANTHEON is going to redo the research on the colors of the eyes. Claude asks the author whether the new data is ready (see `Docs/Pending.md`, item 26).
- The known bugs of the original code are in `Docs/Pending.md`, with the other pending items.
- What stays only in the working folder, out of git, is in `Docs/Git.md`.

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
