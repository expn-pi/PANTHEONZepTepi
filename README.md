# PANTHEON Zep Tepi

PANTHEON Zep Tepi is a program for creating 2D avatars. Users customize their avatar through traits that describe human beings in general, such as height, muscles, nose and hair, and the avatar changes immediately to match. Its development was the author's undergraduate thesis, completed in 2004, and gave rise to the [PANTHEON](https://github.com/expn-pi/PANTHEON) system.

![The Fisico tab of the program, with an avatar and the bars that change its body](Docs/Images/DefaultAvatar.png)

*The images on this page are from [an earlier version](https://github.com/expn-pi/PANTHEONZepTepi/tree/41b184eaa42c0ac77322fedc0b6dcd3d177a9697) of the program.*

It was originally developed in C, with OpenGL. The [first commit](https://github.com/expn-pi/PANTHEONZepTepi/tree/0081c534576ca7fb1075d0b16e8d37c93442cef4) has the code exactly as it was in 2004. At the end of 2026, it received the fixes required by changes in the technologies it depends on and was converted to C++, and its development resumed, to make it compatible with the current PANTHEON system.

## Features

The interface is in Portuguese. Each tab takes care of one part of the avatar:

| Tab | In English | What is in it |
|---|---|---|
| Fisico | Body | Gender, height, breasts, muscles and fat |
| Face | Face | Chin, face fat, mouth, eyes and nose |
| Cabelos | Hair | Size and waviness, or bald |
| Roupas | Clothes | With or without clothes |
| Cores | Colors | Skin, eyes and hair, each one with its melanin and its hue |
| Corpo-Virtual | Virtual body | Opening and saving the avatar |

## How it works

Each avatar is kept in a small XML file, which describes its traits in text, with no data directly related to its drawing. When the file of an avatar is opened, the program translates this description into the corresponding drawing.

The avatar in the first image has every trait at its default value, so its file is almost empty:

```xml
<?xml  version="1.0" encoding="UTF-8"?>
<cv version="0.2">
<gender>-1.000000</gender>
</cv>
```

This other avatar has several traits changed:

<table>
<tr>
<td>

```xml
<?xml  version="1.0" encoding="UTF-8"?>
<cv version="0.2">
<gender>1.000000</gender>
<altura>0.200000</altura>
<musculos>0.620000
<tronco>-0.400000</tronco>
<pernas>-0.200000</pernas></musculos>
<gordura>0.520000
<tronco>-0.340000</tronco>
<pernas>-0.460000</pernas>
<face>-0.460000</face></gordura>
<queixo>-0.940000</queixo>
<pele>
<melanin>-0.620000</melanin>
<hue>0.420000</hue></pele>
<boca>0.440000
<largura>0.700000</largura></boca>
<nariz>0.980000
<largura>-0.980000</largura>
<inclinacao>-0.980000</inclinacao></nariz>
<olhos>0.520000
<inclinacao>-0.960000</inclinacao>
<melanin>0.280000</melanin>
<hue>0.020000</hue></olhos>
<cabelos>0.760000
<ondulacao>0.020000</ondulacao>
<melanin>0.460000</melanin>
<hue>0.040000</hue></cabelos>
</cv>
```

</td>
<td>

<img src="Docs/Images/ExampleAvatar.png" width="420" alt="The Corpo-Virtual tab of the program, with the avatar this file describes">

</td>
</tr>
</table>

`version` is the version of the file format, and `gender` is -1 for a woman and 1 for a man. The colors have two values each: `melanin`, from the lightest color, at -1, to the darkest, at 1, and `hue`, from yellowish, at -1, to reddish, at 1. The other tags are still in Portuguese, until the program adopts the [PANTHEON](https://github.com/expn-pi/PANTHEON) notation:

| Traits | Details |
|---|---|
| `altura`: height | `tronco`: torso |
| `musculos`: muscles | `pernas`: legs |
| `gordura`: fat | `face`: face |
| `queixo`: chin | `largura`: width |
| `pele`: skin | `inclinacao`: tilt |
| `boca`: mouth | `ondulacao`: waviness |
| `nariz`: nose | |
| `olhos`: eyes | |
| `cabelos`: hair | |

Except for gender, the value of each one can be any number from -1.0 to 1.0, and it starts at 0, which is the default choice.

When a trait has the value 0, it is not recorded in the file. In the same way, any trait that the system uses and that is not in the file is taken as having the value 0.

The program still opens the files of its original version, in which each color was a mixture of four others. When one of them is saved again, it changes to the current format.

To form the avatar, the program blends key drawings. Each part of the body was drawn in the average version and in the extreme versions of each trait that changes it. The program interpolates the vertices of these drawings to reach any point between them.

## The origin of PANTHEON

The system this program is part of was originally called Sistema de Corpos Virtuais (Virtual Bodies System), a name that still appears in the title bar of the window. It was renamed [PANTHEON](https://github.com/expn-pi/PANTHEON) to better reflect the main purpose it was developed for: the portability of avatars between different platforms.

The ideas PANTHEON is based on were already here in 2004:

- **The avatar is a description, not a drawing.** This way, each program can show it in its own style.
- **The traits are continuous, not items chosen from a list.** Only gender was still a choice between two sets of drawings. In PANTHEON, it became continuous too.
- **Each program uses the traits it knows and ignores the others.** This way, the same file works in different programs.

## Building and running

The program runs on Windows and Linux, and uses the [freeglut](https://freeglut.sourceforge.net/) library. The code is in `src/`. On Windows, it is built with Visual C++, as a 32-bit console project. On Linux, a single command is enough. The details are in [`Docs/Build.md`](Docs/Build.md).

It must run from the root of the repository, because that is where it reads the drawings from, in `Homem` and `Mulher`, and the avatars, in `Arquivos`. To open one of the examples, go to the Corpo-Virtual tab, click Abrir, type `0` or `expn` and click Abrir again.

## What's next

- Dividing the code into classes (in progress).
- Adapting the program to the current [PANTHEON](https://github.com/expn-pi/PANTHEON) notation.
- Remaking the program to run in web browsers.

## License

The code and the drawings are under the [MIT](LICENSE) license. The tessellation callbacks come from `tess.c`, an example by Silicon Graphics, whose copyright notice is in [`NOTICE`](NOTICE).
