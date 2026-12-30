# Pending items

Updated on 2026-12-30.

## In phase 5

### 21. The system's windows for opening and saving

- The operating system's windows for opening and saving replace the one that the program draws, `FileDialog`, and the text field (decision). The rest of the program should hardly change (hypothesis).
- `AuxAvatarFile` needs to receive the complete path of the file. Today, it builds the path in a space of 50 characters, always in the `Arquivos` folder (fact).
- `TextField` is kept, because it should be useful in the future (decision). When it is used again, it is worth clearing the text at the end of the operation, confirming with Enter and showing a cursor that moves with the arrow keys (the author's ideas). Today, Enter goes into the text as if it were a letter (fact).
- The idea is to use portable-file-dialogs, a single `.h` file, so that it also works on Linux (Claude's suggestion).
- The program only knows that the mouse button was released if its own window receives that notice. If the system's window opens before that, the program may think that the button is still pressed, and open it again (hypothesis, from reading the code).

### 29. The code in English

Everything that can be will be in English (decision). The order is Claude's suggestion:
- What stays, such as `main.cpp`, `Morfo` and `AuxStr`: before the class diagram (item 6).
- What will be written again, such as the algorithms and the structs of `AvatarDrawing`: with stages 7 to 9.
- The folders `Homem`, `Mulher` and `Arquivos`: at any time. The compiler does not check these names, because they are texts in the code.
- The tags of the files: with the notation (item 19).

### 6. Class diagram files

- `Docs/Diagrams.md`, adapted from another project of the author's, and `Docs/ClassDiagram.mmd` are still to be created. The diagram will be updated by hand, as in ThisIsLogic (decision), because the tool that he uses in other projects, `CSharpClassDiagramExtractor`, reads only C# (fact).
- The best moment is before the division of `AvatarDrawing` (item 10), and after the names that stay are in English (Claude's suggestion).

### 10. The division of `AvatarDrawing`

- For now, all the drawing of the avatar is in a single class (fact). It will be divided in stages 7, 8 and 9 (decision).
- The vertices of all the polygons are in a single array. Because of it, the object has 2.4 MB, and cannot be copied (fact).
- The tessellation goes to the polygon class, in stage 7 (decision). The vertices it creates come from a fixed pool of 1000 slots (`_newVertices`), and that limit ends there.
- The author's working folder has, out of git, a draft of the polygon class, in `src - Copia`. It shows the style the author wants, but does not compile yet (fact).
- The texts `*SHAPE_`, used to import the drawings, start with two tabs. If an editor turns them into spaces, the drawings are not loaded (fact).

### 28. Improving the `Avatar` class

- `Morfo` stayed inside it as it was, with names in Portuguese and public fields (fact). It is a temporary solution, to be improved when there is a better view of the whole code (decision).
- Whoever needs the values takes a copy of them. Whether a read-only reference would be simpler is to be evaluated with the class diagram (decision).
- Each group of the notation, such as the muscles and the mouth, can become a class that keeps its own values (Claude's suggestion).

### 26. The colors of the eyes

- PANTHEON is going to redo the research on the colors of the eyes, because the current one was not rigorous (fact).
- In the next conversations, Claude asks the author whether the new data is ready (decision).
- When it is, the table of this program is compared again with the one of the notation, the reddish brown included (see `Docs/Appearance.md`).

## In phase 6

### 19. PANTHEON's notation

- The notation can only be adopted when its list of traits is ready, in PANTHEON's repository (fact). The list will gather what each program already has, so the one of this program still has to be made.
- The files of today will be converted to the notation. It is not a priority, and something close is enough (decision).
- Until 2026-12-29, the sliders stopped at -0.98 and 0.98 (fact). In the conversion, these values can be read as -1 and 1, because they were the most that a person could choose (Claude's suggestion).
- The names in the paths become those of the notation, such as `Curlyness`, which is already `Curliness` there (decision). `Baldness` and `Nakedness` are names that Claude chose, for two toggles that are not saved in the files (fact).
- The reading and the writing went to `AuxAvatarFile` without being organized (fact). It is better to write them again, directly in the new format (Claude's suggestion).

### 22. Muscles and fat as in the notation

They are the only traits here with a general value and parts, and they will work as in the notation (decision).
- Today, each part is shown with the average between its value and the general one. In the notation, a part is worth what is shown, and the general value is the weighted average of the parts (fact).
- In the interface, the general slider will move those of the parts, and each part will move the general one.
- The calculation of the averages is now only in `AvatarDrawing` (fact). As it is about the values, and not about the drawing, it can go to `Avatar` (Claude's suggestion).
- The old files can be converted without changing the avatar, because each part can keep what is shown today (fact).
- The weights of the parts are still missing in the notation (fact). Provisional ones can be used until then (Claude's suggestion).

### 23. Baldness

The Careca toggle will be removed, and the person will be bald when the size of the hair is -1 (decision).
- The shape that the hair has today at -1 will be reached at a larger value, still to be defined, which may depend on the gender.
- Below that value, the hair becomes transparent little by little, until it disappears at -1.
- Only making the drawings transparent will bring problems, which still have to be solved.
- Until then, the toggle keeps working, and is not saved in the files (decision).

## Fixes

### 13. Bugs when opening files

- A file with more than 1000 characters corrupts the memory. The ones that the program saves do not reach that size (fact).
- An old file without the `sexo` attribute closes the program (hypothesis, from reading the code).

### 15. Resizing the window

`AlteraTamanhoJanela` stretches the drawing without keeping its proportion, and the mouse stays in pixels. So the clicks should miss after the window is resized (hypothesis, from reading the code). `reshape` is in `AuxOpenGl` to serve as the base for the fix (decision).

### 25. The outline of the man's chest

On a man with the muscles at about 0 and the fat at about 1, the outline of one side of the chest appears whole. The polygon without an outline that should hide its upper part (`_man.Peitoral[2]` or `_man.Peitoral[3]`, in `AvatarDrawing`) does not cover that side, while the one of the other side does (fact).
- With those values, almost only one of the key drawings is shown, the one with muscles 0 and fat 1. So the problem may be in it (hypothesis).
- The other cases and the cause still have to be found. A test can go through the values of muscles and fat and compare the two sides of the chest, which should look the same (Claude's suggestion).

## Low priority

### 7. Review the rules

Some rules may be more than a project of this size needs, such as preferring plain classes. For now, all of them stay, because it is better to have too many than too few (decision).

### 11. Tessellation of the nose and the breasts

`_drawPolygon3V`, in `AvatarDrawing`, draws the nose and the breasts with `GL_POLYGON`, without tessellation. In a test with 720 drawings, using the tessellation on them gave identical images (fact). So they can use the same method as the other polygons (Claude's suggestion).

### 12. Class code in `.cpp` files

At first, each class lives only in its `.h` (decision). Later, whether it is worth separating the code that usually goes in `.cpp` files is still to be decided.

### 27. The interface in English

- The whole interface will be translated to English (decision). When to do it is still to be decided.
- The images of the README, in `Docs/Images`, are from the commit `41b184e`, and will only be redone after that, so that the repository stays presentable (decision). They show dressed avatars: the program just opened, in the Fisico tab, and `expn`, in the tab that is now called Arquivo.

### 24. The old color palette

The palette that the sliders of the colors replaced (`TabCor`) may serve for the colors of the clothes, because the author likes its look (decision). It is no longer in the code, but it is in the commit `f65f6ec`, in `main.cpp` (fact).
