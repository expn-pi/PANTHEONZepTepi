# Pending items

Updated on 2026-12-26.

## In phase 5

### 18. How the value reaches the avatar

The value must reach the avatar through a getter, a setter or an event, and the `_values` table of `AvatarCustomizer` does not stay (decision). Today, it keeps pointers to the fields of `Morfo`, and `AvatarCustomizer` writes through them (fact). Which of the three ways to use is still to be decided. It is worth solving this before the next tabs, because each new slider would go into the table (Claude's suggestion).

### 14. Tabs and components still to be made

They belong to stage 4 (see `CLAUDE.md`, Plan):
- Each tab becomes a class that inherits from `Tab` and keeps its own components (decision). `HairTab` is ready and serves as the model. Fisico (8 sliders and the gender toggle), Face (9 sliders), Roupas (the Pelado(a) toggle), Cores and Corpo-Virtual are still missing.
- Of the components, only the color palette is missing (`TabCor`; see item 20). The window for opening and saving files (`Arquivo`) gives way to the system's own (see item 21).
- `Barra` and `CreateAndRunButton`, in `main.cpp`, are temporary links (fact). The first goes away, along with the `Desloc` field, when the Fisico and Face tabs keep their own sliders. The second goes away when the Corpo-Virtual tab keeps its own buttons.

### 20. Colors with `Melanin` and `Hue`

- The colors of the skin, the hair and the eyes will have two sliders each, as in the PANTHEON Avatar Builder, with the values copied from there (decision). Claude will need access to those values.
- Today's palette (`TabCor`) is kept, because the author likes its look and it may serve for the clothes (decision). How to keep it outside `main.cpp` is still to be decided.

### 21. The system's windows for opening and saving

- The operating system's windows for opening and saving replace the `Arquivo` function and the text field (decision).
- `TextField` is kept, because it should be useful in the future (decision). When it is used again, it is worth clearing the text at the end of the operation, confirming with Enter and showing a cursor that moves with the arrow keys (the author's ideas). Today, Enter goes into the text as if it were a letter (fact).
- The idea is to use portable-file-dialogs, a single `.h` file, so that it also works on Linux (Claude's suggestion).
- The program only knows that the mouse button was released if its own window receives that notice. If the system's window opens before that, the program may think that the button is still pressed, and open it again (hypothesis, from reading the code).

### 19. The file format and the PANTHEON Avatar Builder

- In the medium term, this program and the PANTHEON Avatar Builder will converge, both in what the files record and in what changes in the avatar. The file format starts to change soon (decision).
- The standard of the files will be in PANTHEON's repository, and will say what each program does with what it cannot interpret (decision).
- Several features still exist only here, such as the nose, the mouth, the shape of the face and the color of the eyes. Some are simpler in 2D, and others in 3D (fact).
- In stage 5, it may be better to write the reading and the writing directly in the new format, instead of organizing the old one (Claude's suggestion).
- The paths of the commands already use PANTHEON's names. The exception is `Baldness`, of the Careca toggle: Claude chose that name, and it is still to be confirmed (fact).

### 17. Migration of `sexo` to gender

The old name is still in the `sexo` attribute of the XML files, in `Salvar` and `Abrir`, which write and read that attribute, and in `Morfo.Sexo` (fact; see `CLAUDE.md`, Gender, instead of sex). The files and the two functions must change together, because `Abrir` looks for the word `sexo` in the file without checking whether it was found (fact). The best moment is the change of the file format (item 19), and the new name would be `Gender`, the same as PANTHEON's (Claude's suggestion, still to be decided).

### 10. The tessellation

The tessellation goes to the polygon class, in stage 7 (decision). The vertices it creates come from a fixed pool of 1000 slots (`_newVertices`, in `main.cpp`), and that limit ends there. The author's working folder has, out of git, a draft of that class and of the color class, in `src - Copia`. It shows the style the author wants, but does not compile yet (fact).

### 6. Class diagram files

`Docs/Diagrams.md`, adapted from PANTHEON's, and `Docs/ClassDiagram.mmd` are still to be created. The diagram will be updated by hand, as in ThisIsLogic (decision), because PANTHEON's tool, `CSharpClassDiagramExtractor`, reads only C# (fact).

## Fixes in `main.cpp`

### 13. Bugs in `Salvar` and `Abrir`

Three bugs of the original code (facts):
- `Salvar` records the overall fat only when the overall muscles are not at 0, because the condition tests `Morfo.Musculos.Valor` instead of `Morfo.Gordura.Valor`.
- `Abrir` does not blend the clothes again, and paints the breasts with the color of the skin even when the avatar is dressed. The clothes are right only after going through the Fisico and Roupas tabs.
- `Abrir` reads the file into a space of 1000 characters, without checking its size, and a larger file corrupts the memory. The files that the program saves do not reach that size.

### 15. Resizing the window

`AlteraTamanhoJanela` stretches the drawing without keeping its proportion, and the mouse stays in pixels. So the clicks should miss after the window is resized (hypothesis, from reading the code). `reshape` is in `AuxOpenGl` to serve as the base for the fix (decision).

### 16. A variable read without a value

In `Arquivo`, when no button was clicked, the local variable `Funcao` is read without having received a value (fact).

## Low priority

### 7. Review the rules

Some rules may be more than a project of this size needs, such as preferring plain classes. For now, all of them stay, because it is better to have too many than too few (decision).

### 11. Tessellation of the nose and the breasts

`DesPolig3V` draws the nose and the breasts with `GL_POLYGON`, without tessellation. In a test with 720 drawings, using the tessellation on them gave identical images (fact). So they can use the same method as the other polygons (Claude's suggestion).

### 12. Class code in `.cpp` files

At first, each class lives only in its `.h` (decision). Later, whether it is worth separating the code that usually goes in `.cpp` files is still to be decided.
