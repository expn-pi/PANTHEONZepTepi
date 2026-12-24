# Pending items

Updated on 2026-12-24.

## In phase 5

### 14. Components still to be made

They belong to stage 4 (see `CLAUDE.md`, Plan):
- Slider (`Barra`, used 19 times). The value stays in the class itself, and whoever uses the slider reads it through a getter (decision). Which class will keep the 19 sliders is still to be decided. Today, `Morfo` keeps the position (`Desloc`) and the value (`Valor`) of each one (fact).
- Text field (`Leitura`), color palette (`TabCor`) and the window for opening and saving files (`Arquivo`).

`CreateAndRunButton`, in `main.cpp`, is a temporary link. It goes away when the window for opening and saving files keeps its own buttons.

### 17. Migration of `sexo` to gender

The old name is still in the `sexo` attribute of the XML files, in `Salvar` and `Abrir`, which write and read that attribute, and in `Morfo.Sexo` (fact; see `CLAUDE.md`, Gender, instead of sex). The files and the two functions must change together, because `Abrir` looks for the word `sexo` in the file without checking whether it was found (fact). The best moment is stage 5, and the new name in the files would be `genero`, in Portuguese like the rest of them (Claude's suggestion, still to be decided).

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
