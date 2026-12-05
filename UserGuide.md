# PLT User Guide

**Boys Town National Research Hospital**
*Stephen Neely*

## Abstract

PLT transforms a text file containing keywords, parameters, and data that describe a graph into output compatible with several soft and hard copy graphics devices. Keywords and parameters are described in this document, and examples of input text files are provided along with their resulting graphs. Graphics formats supported by PLT include PostScript, EPS, EMF, SVG, and CGM, in addition to onscreen displays.

---


## Installation

### Windows
Visual Studio project files are available for building on Windows. 
1. Open the `VS18` directory.
2. Open the `plt.sln` solution file in Visual Studio.
3. Build the solution using the Visual Studio IDE (`Build` > `Build Solution`).
4. Run `Setup` if utilizing the packaged installer.

### MacOS
A Makefile is provided for MacOS. You can build and install PLT from the terminal using:
```bash
make -f makefile.mac clean
make -f makefile.mac build
sudo make -f makefile.mac install
```

### Linux
A Makefile is provided for Linux. You can build and install PLT from the terminal using:
```bash
make -f makefile.lnx clean
make -f makefile.lnx build
sudo make -f makefile.lnx install
```

---


## Introduction

The PLT program generates plots that are defined by pltfiles. Pltfiles are ASCII files with a keyword, a transfer of control, a numeric parameter, a string parameter, a message, a macro, or data values on each line.

The maximum number of characters on any input line is 1024. The maximum number of data columns is 64.


## Tutorial

Welcome to PLT, a powerful, script-driven plotting program. This tutorial will walk you through the creation of a simple PLT file, step by step, demonstrating how to customize axes, plot data, and add annotations to create a publication-quality graph.

### 1. The Basics of PLT Files

A PLT script is a plain ASCII text file. It contains parameter values and commands that dictate how your data is plotted. 

**Key Syntax Rules:**
- **Plain Text Only:** Do not use rich text formats (like Word `.doc`). Save your file as "Text Only" or use a code editor.
- **Combining Parameters:** Multiple parameters can be combined on a single line if separated by a colon surrounded by spaces (` : `). For example: `xlength=7.0 : xmin=1.0 : xmax=21.0`.
- **First Four Characters:** PLT only requires the first four characters of a parameter or command. For example, `xlength=7.0` and `xlen=7.0` are identical.
- **Case Insensitive:** Parameters and commands can be written in uppercase or lowercase (`XMIN=1.0` is the same as `xmin=1.0`).
- **Comments:** Any text following a semicolon (`;`) is treated as an internal comment and ignored by the program. For example: `; this is a comment`.

### 2. Your First Plot

The simplest way to learn PLT is to start with a blank canvas. In your command line, type:
`plt nul` (or an empty file).
This produces an empty plot with default axes ranging from 0 to 10. PLT assumes default values for any parameters you haven't explicitly defined.

Let's build a real plot. Create a new text file named `test.plt` in your editor. We will be plotting the average monthly temperature for three U.S. cities over a year. 

### 3. Setting Up the Plot Area

First, let's define the physical dimensions and position of our graph on the page. We want a "landscape" orientation (wider than it is tall). 

Add the following lines to `test.plt`:
```text
xlength=7.0       ; Make the x-axis 7 inches wide
ylength=5.0       ; Make the y-axis 5 inches tall
xllc=1.9          ; Move the lower-left corner 1.9 inches from the left edge
header=no         ; Remove the default footer/header from the page
```

### 4. Customizing Tick Marks and Axes

By default, tick marks face outward. Let's make them face inward, reduce their size, and orient the y-axis numbers horizontally so they are easier to read.

```text
ticdir=inward     ; Point tick marks inward
ticsiz=0.5        ; Make tick marks half their normal size
yhor=yes          ; Orient the y-axis numbers horizontally
```

Next, let's establish the data range for our axes. We have 12 months (x-axis) and temperatures ranging from 0 to 100°F (y-axis). 

```text
xmin=1 : xmax=12  ; Set x-axis range from 1 to 12
ymin=0 : ymax=100 ; Set y-axis range from 0 to 100
```

By default, PLT divides the x-axis into 5 intervals, which results in awkward month numbering (1, 3, 5, 8, etc.). We need exactly 11 intervals to get a tick mark for every month. Additionally, we want to leave some padding on the left and right edges so the first and last months don't sit exactly on the borders. We can do this by using only 85% of the x-axis length for the data.

```text
xint=11           ; Create 11 intervals (12 tick marks) on the x-axis
xpercent=85       ; Use 85% of the x-axis length to prevent edge crowding
```

### 5. Adding Axis Labels

Now we'll label our axes. To include special symbols, like the degree symbol (°), PLT uses special escape sequences. The degree symbol corresponds to character 48 in the alternate font set, written as `^|48|^` or `^0^`.

```text
xlabel=Month (1973)
ylabel=Average Monthly Temperature (^|48|^F)
```

We can also replace the numbers on the x-axis with the letters for each month (J, F, M, A...). The `xannot` parameter allows us to specify text substitutions for specific x-values:

```text
xannot= 1,J 2,F 3,M 4,A 5,M 6,J 7,J 8,A 9,S 10,O 11,N 12,D
```

### 6. Entering Data and Plot Types

We are ready to add our data. We want a graph with both symbols and connecting lines. We will use different symbols for each city: unfilled squares (symbol=0) for Eureka, unfilled circles (symbol=1) for Lincoln, and unfilled triangles (symbol=2) for Newark. All cities will use a solid connecting line (lintype=0).

```text
pltype=both       ; Plot both symbols and lines
lintype=0         ; Use a solid line (default)
```

Now, we enter the data. The data values are entered in X Y pairs. The `plot` command tells PLT to draw the accumulated data before moving on to the next set.

```text
; --- Eureka, CA Data ---
symbol=0
data
1 47.3
2 50.7
3 47.4
4 50.1
5 52.0
6 55.1
7 55.6
8 54.8
9 57.1
10 52.1
11 51.4
12 51.2
plot              ; Draw the Eureka data
```
*(Repeat the symbol change and data entry for the remaining cities, ending each block with the `plot` command).*

### 7. Adding a Legend and Title

To make our graph readable, we need a legend. In PLT, text annotations are called "messages." We can place a message anywhere using X and Y coordinates (in inches from the lower-left corner). 

Special codes can insert symbols and line samples directly into the message text: `|0|` inserts the unfilled square symbol, and `|_0|` inserts a sample of line type 0.

```text
msgsiz=0.80 : msgdata=yes
1,90,"|0||_0||0| Eureka, CA
|1||_0||1| Lincoln, NE
|2||_0||2| Newark, NJ"
```

Notice we used `msgdata=yes`. This allows you to place a message using data coordinates instead of inches. In this case, the legend starts at X=1 (January) and Y=90 (90°F).

Finally, let's add a main title centered over the plot. 

```text
msgdata=no        ; Revert back to absolute inches for positioning
msgsiz=1.5        ; Make the title text larger
mhalign=center    ; Center the text horizontally around the specified point
3.5, 5.75, "Average Monthly Temperature for Three Cities (^|48|^F)"
```

### 8. Finalizing the Plot

At the end of your file, you can optionally include the `finish` command to explicitly halt processing. 

Save your `test.plt` file and run `plt test.plt` in your terminal. You now have a complete, customized, publication-quality plot! 


## Reference

### <span id="_Keywords"></span>Keywords

<span style="font-family:Arial"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">Keywords
have no arguments or values associated with them, but cause an action or
change of mode. </span><span style="font-family:Arial">Only the first
four characters are necessary to specify a keyword.</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">DATA</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Empties the data list.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">DATLIST</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Prints contents of data buffer. An optional filename may be specified.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">EXIT</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Immediately terminates the program.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">FILTER</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Removes data values that are not within the range specified by XMIN, YMIN, XMAX, and YMAX.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">FINISH</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Terminates and closes plot file.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">KEEP</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Plots data and keeps data for re-plotting.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">LOAD</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Append saved data to current data.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">NEWFRAME</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Begin a new plot frame on the current page.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">NEWPAGE</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Advances to a new page.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">NEWRANGE</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Begin a new range of X and/or Y values in the current frame.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">PALETTE</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Uses data to set RGB color palette.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">PLAY</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Interprets data as musical notes.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">PLOT</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Plots data and frame if necessary. Empties data list.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">PRMLIST</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Prints out the current parameter values.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">RESET</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Sets all parameters to their default values.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">SAVE</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Save and clear data for later access by xsav, ysav, and zsav functions.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">STAT</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Updates internal variables that describe statistics related to the data.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">UWPH</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Unwrap phase by minimizing slope (assumes cycle=1).</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">VARLIST</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Prints out the current user variable values. An optional filename may be specified.</span> |

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### <span id="_Auxiliary_Files"></span>Auxiliary Files

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

These commands have a file name as an argument.   If  "." does not
appear in the filename then a default extension is added.

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">BDATA</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Includes specified file as a binary data file.</span> |
| CALL | Transfers control to another file. |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">INCLUDE</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Includes specified file as a ".plt" file.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">STDFNT</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Load external font file as the standard font.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">ALTFNT</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Load external font file as the alternate font.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">SYMFNT</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Load external font file as the symbol font.</span> |

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### <span id="_Numeric_Parameters"></span>Numeric Parameters

<span style="font-family:Arial"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">Numeric
parameters are followed by "=" and either a number or a word. 
</span><span style="font-family:Arial">Only the first four characters
are necessary to specify a parameter name.
<span style="color:black; layout-grid-mode:line">Default values are
given below after each parameter name.  The numbers in brackets refer to
Notes at the end.</span></span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |  |
|----|----|----|
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ANNCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Annotation color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ANNLWT</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Annotation line weight. \[1\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ANNSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Annotation size. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ARONUM</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Arrowhead drawn at last position (1), first position (-1), or both (2). \[9\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">AROSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Arrowhead size. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">AROTIP</span> | <span style="layout-grid-mode:line">0.1</span> | <span style="layout-grid-mode:line">Thickness of arrowhead tip (typically between 0 and 1). \[9\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">AROWID</span> | <span style="layout-grid-mode:line">0.5</span> | <span style="layout-grid-mode:line">Width of arrowhead (typically between 0 and 1).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">AXCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Axes color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">AXLWT</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Axes line weight. \[1\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">BGCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Background color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">CDEXT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Extend cumulative distribution to XMIN and XMAX. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">CLIP</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Clip lines at frame boundary. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">CORNER</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Draw axis frame corners when XPERCENT or YPERCENT are less than 100. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">COUNT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Use YDATA for cumulative distribution counts. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">EBNUM</span> | <span style="layout-grid-mode:line">2</span> | <span style="layout-grid-mode:line">Number of error bars: 0 = none, 1 = upper bar only, 2 = both upper and lower, -1 = lower bar only.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">EBWID</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Width of error bars scale factor. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ECHO</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Echo each input line read. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">FGCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Foreground color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">FILCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Fill color for symbols 10-19. \[8\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">FNCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Fountain color. Specifies a different background color at the top of the page which gradually changes to BGCOL toward the bottom of the page. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">GAPSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls size of gap between line segments for plotting symbols. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">GRDCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Grid color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">GRDLWT</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Grid line weight. \[1\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">GRDSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Grid line pattern size. \[7\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">GRDTYPE</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Grid line type: 0 = solid lines, 1 = dotted lines, \>1 = dashed lines.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">GRID</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Plot grid lines at major intervals. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">HEADER</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Date, time, filename and page number printed at bottom of plot. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">LABCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Label color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">LABLWT</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Label line weight. \[1\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">LABSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Label size. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">LINSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Plot line pattern size. \[7\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">LINTYPE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Plot line type: 0 = solid lines, 1 = dotted lines, \>1 = dashed lines.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MAGNIFY</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Magnify entire plot by this scale factor.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MHALIGN</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Interpret MXLLC as a position for alternate message string horizontal alignment: 0=Normal, 1=Left, 2=Center, 3=Right.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MHKEY</span> | <span style="layout-grid-mode:line">3</span> | <span style="layout-grid-mode:line">Controls horizontal size of shade boxes and lines in messages and axis labels. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MHSP</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Controls horizontal spacing between characters in messages relative to their height.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MHXP</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls horizontal expansion of characters in messages.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MSGANGLE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Message angle (degrees counterclockwise from x-axis).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MSGCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Message color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MSGDAT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Interpret MXLLC and MYLLC in coordinate system of the data instead of inches relative to XLLC and YLLC. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MSGLWT</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Message line weight. \[1\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MSGSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Message size. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MSLANT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Italic slant of characters in messages in degrees clockwise from upright.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MVALIGN</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Interpret MYLLC as a position for alternate message string vertical alignment: 0=Normal, 1=Top, 2=Cap, 3=Half, 4=Base, 5=Bottom.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MVKEY</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls vertical size of shade boxes and symbols in messages. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MVSP</span> | <span style="layout-grid-mode:line">1.64</span> | <span style="layout-grid-mode:line">Controls vertical spacing between lines in messages and axis labels.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MXDAT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Interpret MXLLC in coordinate system of the data instead of inches relative to XLLC. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MXLLC</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Message location in the x direction (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MYDAT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Interpret MYLLC in coordinate system of the data instead of inches relative to YLLC. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">MYLLC</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Message location in the y direction (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">NDATA</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Number of times that each data line is read.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">NORM</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Normalize cumulative and frequency plots to 1. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">OPENAX</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Leave the top and right side of axes open. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">PLTCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Plot color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">PLTLWT</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Plot line weight. \[1\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">PLTYPE</span> | <span style="layout-grid-mode:line">3</span> | <span style="layout-grid-mode:line">Plot type: 1 = Symbols only, 2 = Lines only, 3 = Both symbols and lines, 4 = Histogram, 5 = Rectangles, 6 = Polygon, 7 = Wave, 8 = contiGuous rectangles, 9 = Cumulative, and 10 = Frequency. (Single letter is sufficient.)</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RANSKP</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Right annotation skip. \[5\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RAXIS</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Right axis: 1=on, 0=off.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RBREAK</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Right-axis break location (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RCYCLE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Number of logarithmic cycles in the right axis.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RINT</span> | <span style="layout-grid-mode:line">5</span> | <span style="layout-grid-mode:line">Right-axis intervals for tick marks. \[4\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RMAX</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Right-axis maximum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RMIN</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Right-axis minimum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ROTATE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Rotate plot: 0 = no rotation, 1 = 90 degrees, 2 = 180 degrees, and 3 = 270 degrees.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RPERCENT</span> | <span style="layout-grid-mode:line">100</span> | <span style="layout-grid-mode:line">Percent of right axis used to position the limits.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RSHIFT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Right-axis shift of tick marks and annotations (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RTICK</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls length of the tick marks on the right axis. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SHADE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Shade in the histogram bars: 0=Hollow, 1=Solid, (2-39)=Hatch. SHADE value 40 fills the area with a gray value between black and white (see SHDGRAY). SHADE values 41-79 are the same as 1-39 except that the interior is filled with gray before the hatch pattern and outline are drawn.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SHDCOL</span> | <span style="layout-grid-mode:line">-1</span> | <span style="layout-grid-mode:line">Shade color. \[6\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SHDGRAY</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Gray area fill for SHADE values 41-79. The gray values range from 0 (black) to 1 (white).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SHDLWT</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Shade hatch line weight. \[1\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SIZFAC</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Size factor. Controls size of everything. For negative values PLT does not change the sizes from frame to frame. Positive values instruct PLT to compute sizes as if average axis length was equal to SIZFAC.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SMOOTH</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Smooth the data. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SOLID</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Solid symbols are produced if possible. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SORT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Sort data in order of increasing x values. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SPLINE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Draw a B-spline instead of connecting points for PLTYPE=2 or 3.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">STEM</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Draw a stem plot instead of connecting points for PLTYPE=2 or 3. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SYMANG</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Rotation angle of symbol (degrees counter-clockwise) relative to normal orientation.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SYMBOL</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Symbol represents the number of symbol to plot (0-31).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SYMSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Symbol size. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TANSKP</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Top annotation skip. \[5\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TAXIS</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Top axis: 1=on, 0=off.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TBREAK</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Top-axis break location (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TCYCLE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Number of logarithmic cycles in the top axis.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TICDIR</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Tick direction: value of "inward” produces tick marks pointing inward. Otherwise, they are outward.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TICSIZ</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls length of the tick marks on all axes. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TINT</span> | <span style="layout-grid-mode:line">5</span> | <span style="layout-grid-mode:line">Top-axis intervals for tick marks. \[4\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TMAX</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Top-axis maximum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TMIN</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Top-axis minimum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TPERCENT</span> | <span style="layout-grid-mode:line">100</span> | <span style="layout-grid-mode:line">Percent of top axis used to position the limits.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TSHIFT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Top-axis shift of tick marks and annotations (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TTICK</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls length of the tick marks on the top axis. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">VXLLC</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">X dimension virtual page offset (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">VYLLC</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Y dimension virtual page offset (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">WXLEN</span> | <span style="layout-grid-mode:line">10.5</span> | <span style="layout-grid-mode:line">X dimension virtual page length (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">WXLLC</span> | <span style="layout-grid-mode:line">10.5</span> | <span style="layout-grid-mode:line">X dimension virtual page offset from lower-left corner (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">WYLEN</span> | <span style="layout-grid-mode:line">8</span> | <span style="layout-grid-mode:line">Y dimension virtual page length (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">WYLLC</span> | <span style="layout-grid-mode:line">8</span> | <span style="layout-grid-mode:line">Y dimension virtual page offset from lower-left corner (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XANSKP</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">X-axis annotation skip. \[5\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XAXIS</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">X axis: 1=on, 0=off.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XBREAK</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">X-axis break location (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XCYCLE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Number of logarithmic cycles in the x-axis.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XGAIN</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Scale factor applied to X data before plotting.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XINT</span> | <span style="layout-grid-mode:line">5</span> | <span style="layout-grid-mode:line">X-axis intervals. \[4\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XLEN</span> | <span style="layout-grid-mode:line">6</span> | <span style="layout-grid-mode:line">X-axis length (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XLLC</span> | <span style="layout-grid-mode:line">2.2</span> | <span style="layout-grid-mode:line">Location of lower-left corner of axes in x direction (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XMAX</span> | <span style="layout-grid-mode:line">10</span> | <span style="layout-grid-mode:line">X-axis maximum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XMIN</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">X-axis minimum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XOFST</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Offset applied to x data before plotting.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XPERCENT</span> | <span style="layout-grid-mode:line">100</span> | <span style="layout-grid-mode:line">Percent of x axis used to position the limits.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XSHIFT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">X-axis shift of tick marks and annotations (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XTICK</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls length of the tick marks on the bottom axis. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YANSKP</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Y-axis annotation skip. \[5\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YAXIS</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Y axis: 1=on, 0=off.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YBREAK</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Y-axis break location (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YCYCLE</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Number of logarithmic cycles in the y axis.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YGAIN</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Scale factor applied to Y data before plotting.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YHOR</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Place the labels on the y axis horizontally. \[3\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YINT</span> | <span style="layout-grid-mode:line">5</span> | <span style="layout-grid-mode:line">Y-axis intervals. \[4\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YLEN</span> | <span style="layout-grid-mode:line">6</span> | <span style="layout-grid-mode:line">Y-axis length (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YLLC</span> | <span style="layout-grid-mode:line">1.5</span> | <span style="layout-grid-mode:line">Location of lower-left corner of axes in y direction (inches).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YMAX</span> | <span style="layout-grid-mode:line">10</span> | <span style="layout-grid-mode:line">Y axis maximum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YMIN</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Y axis minimum value.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YOFST</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Offset applied to y data before plotting.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YPERCENT</span> | <span style="layout-grid-mode:line">100</span> | <span style="layout-grid-mode:line">Percent of y axis used to position the limits.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YSHIFT</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Y-axis shift of tick marks and annotations (percent).</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YTICK</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Controls length of the tick marks on the left axis. \[2\]</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ZGAIN</span> | <span style="layout-grid-mode:line">1</span> | <span style="layout-grid-mode:line">Scale factor applied to z data before plotting.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ZOFST</span> | <span style="layout-grid-mode:line">0</span> | <span style="layout-grid-mode:line">Offset applied to z data before plotting.</span> |

<span style="layout-grid-mode:line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> \_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_\_</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

Note 1: Negative values select absolute line weights, positive values
multiply the default line weight, and zero eliminates the lines.

<span style="font-family:Arial; color:black;layout-grid-mode:line"> </span>

<span style="font-family:Arial; color:black;layout-grid-mode:line">Note
2: Positive values are used as multipliers of default size.  Negative
values are used as absolute size in inches.</span>

<span style="font-family:Arial; color:black;layout-grid-mode:line"> </span>

<span style="font-family:Arial; color:black;layout-grid-mode:line">Note
3: YES = Y = 1 and NO = N = 0.</span>

<span style="font-family:Arial; color:black;layout-grid-mode:line"> </span>

<span style="font-family:Arial; color:black;layout-grid-mode:line">Note
4: Intervals for tic marks are of the form MM.N where MM and N are the
number of major and minor intervals respectively.   Zero value indicates
axis line with no tick marks.</span>

<span style="font-family:Arial; color:black;layout-grid-mode:line"> </span>

<span style="font-family:Arial; color:black;layout-grid-mode:line">Note
5: If set to zero no annotations are to be skipped. Positive values
indicate the number of annotations to be skipped.  The first digit after
the decimal point indicates an offset to the first annotation not
skipped. Negative values produce no annotations.</span>

<span style="font-family:Arial; color:black;layout-grid-mode:line"> </span>

Note 6: The interpretation of color is device dependent. A small
positive value selects a pen number (1-9) on pen plotter devices  (HPGL
and Tektronix) and selects a predefined color index (0-15) on other
devices that support color output (PC, PostScript, and CGM).  A negative
value for FGCOL, BGCOL, or FNCOL indicates that device default colors
should be used.   A negative value for all other color parameters
indicates that the color should be set to the same value as FGCOL.

<span style="font-family:Arial; color:black;layout-grid-mode:line"> </span>

Note 7: The line pattern size controls the length of the dash plus space
for line types greater than  (or equal to) 1.   Negative values select
absolute pattern size in inches, positive values multiply the default
pattern size.

 

Note 8: A negative value for this parameter indicates the fill color
should be the same value as PLTCOL. A positive value is an index into
the PLT color palette.

 

Note 9: Arrowheads are only drawn for PLTYPE=2 (lines). If AROTIP is
greater than 0, then arrowhead will be filled with color specified by
SHDCOL.

 

 

### <span id="_String_Parameters"></span>String Parameters

<span style="font-family:Arial"> </span>

String parameters are followed by an equal sign and a string. Only the
first four characters are necessary to specify a parameter name. The
default value of all string parameters is a NULL string.

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RANNOT</span> | <span style="layout-grid-mode:line">Right-axis annotation.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RFMT</span> | <span style="layout-grid-mode:line">Right-axis annotation format.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">RLABEL</span> | <span style="layout-grid-mode:line">Right-axis label.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">SELECT</span> | <span style="layout-grid-mode:line">Logical expression specifying selection of data rows.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TANNOT</span> | <span style="layout-grid-mode:line">Top-axis annotation.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TFMT</span> | <span style="layout-grid-mode:line">Top-axis annotation format.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">TLABEL</span> | <span style="layout-grid-mode:line">Top-axis label.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XANNOT</span> | <span style="layout-grid-mode:line">X-axis annotation.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XDATA</span> | <span style="layout-grid-mode:line">X data definition.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XFMT</span> | <span style="layout-grid-mode:line">X-axis annotation format.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">XLABEL</span> | <span style="layout-grid-mode:line">X-axis label.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YANNOT</span> | <span style="layout-grid-mode:line">Y-axis annotation.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YDATA</span> | <span style="layout-grid-mode:line">Y data definition.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YFMT</span> | <span style="layout-grid-mode:line">Y-axis annotation format.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">YLABEL</span> | <span style="layout-grid-mode:line">Y-axis label.</span> |
| <span style="font-family:&quot;Courier New&quot;;layout-grid-mode:   line">ZDATA</span> | <span style="layout-grid-mode:line">Z data definition.</span> |

<span style="font-family:Arial;color:black;layout-grid-mode:line"> </span>

<span style="layout-grid-mode:line">The parameters XDATA, YDATA, and
ZDATA are interpreted as arithmetic expressions that may include column
numbers, which are specified as \$1, \$2, …, \$64. </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### <span id="_Messages"></span>Messages

<span style="font-family:Arial"> </span>

Messages are quoted strings, which may be several lines long.  The
position of the message may be specified immediately preceding the open
quote on the first line of the message or by setting the parameters
MXLLC and MYLLC.

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### <span id="_Macros"></span>Macros

<span style="font-family:Arial"> </span>

Macros are invoked by a line that begins with "%macro_name" followed by
up to 99 arguments  (delimited by spaces). There are five internal
macros, %define, %undefine, %repeat, %for, and %msg. 

**%define \<macro_name\>**

New macros may be defined using the %define macro.  The first argument
of %define is the new macro name (without the % character) and the
second argument may contain the body of the new macro.  If the %define
macro has no second argument, the body of the new macro will be obtained
from the succeeding lines of the pltfile up to a line that begins with
“%%".  Occurrences of \$1, \$2 ... \$99 within the body of the macro are
replaced by arguments when the new macro is invoked.

**%undefine \<macro_name\>**

The %undefine macro removes the macro definition. 

**%msg \<x\> \<y\> \<format\> …**

Formatted messages are produced by the %msg macro.  The first two
arguments are the x and y locations used to located the message on the
plot.  The third argument is a format string, which may contain C-style,
floating-point format specifications embedded in text. For each
floating-point specification in the format string, there should be an
additional argument with an arithmetic expression for the value of the
corresponding floating-point number.

**%repeat \<count\>**

The %repeat macro is similar to the %define macro except that the first
argument is a repeat count instead of a new macro name.  Any occurrence
of \$0 in the macro body will be replaced by an index of the current
iteration.

**%for \<item\> …**

The %for macro is similar to the %repeat macro except that the number of
repetitions is determined by the number of arguments on the first line. 
Any occurrence of \$0 in the macro body of %for will be replaced by an
index of the current iteration. Any occurrence of \$1 in the body of
%for will be replaced by the corresponding argument on the first line.

In addition to these internal macros, PLT has one pre-installed macro. A
pre-stalled macro differs from an internal macro in that its definition
can be replaced by a new definition or removed by %undefine.

**%straline \<slope\> \<y_intercept\> \<lintype\> \<x1\> \<x2\>**

draws a line between x1 and x2 with the specified slope, y_intercept,
and lintype, also assigns to the variables a & b the y-values at x1 &
x2.

 

 

### <span id="_Functions"></span>Functions

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">Any
macro that is defined by a single arithmetic statement may also be used
as a function within another arithmetic statement. Functions are invoked
by the function name followed by parentheses. Any function arguments are
delimited by commas within the parentheses.  In addition to user-defined
functions, there are several internally defined functions:</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">abs(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">absolute value of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">atan(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">arctangent of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">atanh(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">inverse hyperbolic tangent of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">ceil(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">least integer greater than x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">cos(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">cosine of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">cms(x,y)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">complex magnitude squared</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">cmr(x,y,u,v)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">complex multiply real part</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">cmi(x,y,u,v)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">complex multiply imaginary part</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">cdr(x,y,u,v)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">complex divide real part</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">cdi(x,y,u,v)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">complex divide imaginary part</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">erf(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">error function of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">exp(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">natural number e to the power of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">floor(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">greatest integer less than x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">ifelse(c,x,y)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns x if c is non-zero, otherwise returns y</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">limit(a,x,b)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns a if x is less than a, returns b if x is greater than b, otherwise returns x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">ln(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">natural logarithm of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">log(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">base 10 logarithm of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">max(x,y,...)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">maximum value of x, y, ... </span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">min(x,y,...)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">minimum value of x, y, ... </span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">round(n)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">nearest integer</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">select(n,...)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">return the nth argument after the first argument</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">sin(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">sine of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">sqrt(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">square-root of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">tan(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">tangent of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">tanh(x)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">hyperbolic tangent of x</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">xdat(i)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns the i-th value from the x-data list</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">xsav(i)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns the i-th value from the x-save list</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">ydat(i)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns the i-th value from the y-data list</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">ysav(i)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns the i-th value from the y-save list</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">zdat(i)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns the i-th value from the z-data list</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">zsav(i)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">returns the i-th value from the z-save list</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">zdev(p)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">converts percentile score to z-score</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">ztop(z)</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">converts z-score to percentile score</span> |

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### <span id="_Internal_Variables"></span>Internal Variables

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

Internal variables values can be used in arithmetic expressions.  These
variables are identified by names that begin with \`\`\$''.  Most of the
internal variables represent statistics that are computed from the data
when the keyword STAT is used:

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$corr_xy</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">correlation between x-data and y-data values</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$lr_a</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">linear-regression coefficient a in y=a+bx</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$lr_b</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">linear-regression coefficient b in y=a+bx</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$lr_c</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">linear-regression coefficient c in x=c+dy</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$lr_d</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">linear-regression coefficient d in x=c+dy</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$n</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">number of data values</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$sum_x</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">sum of x-data values</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$sum_xx</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">sum of x-data values squared</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$sum_xy</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">sum of x-data values times y-data values</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$sum_y</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">sum of y-data values</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$sum_yy</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">sum of y-data values squared</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$x_max</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">maximum value of x-data</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$x_mean</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">mean value of x-data</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$x_min</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">minimum value of x-data</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$x_sd</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">standard deviation of x-data values</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$y_max</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">maximum value of y-data</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$y_mean</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">mean value of y-data</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$y_min</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">minimum value of y-data</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$y_sd</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">standard deviation of y-data values</span> |

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">There
are three additional internal variables:</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$device</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">number of the current output device</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$random</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">random    number,   uniformly   distributed between zero and one.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$x</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">current x-data value, useful  for  defining y=f(\$x)</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$y</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">current y-data value</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$z</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">current z-data value</span> |

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### External Fonts

<span style="font-family:Arial"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">The 
internal  definitions  that plt program normally uses for symbols and
text characters can be replaced by loading external  definitions  from
plt font files.  Use SYMFNT to redefine symbols, STDFNT to redefine the
standard  character  set and ALTFNT to replace the alternate character
set (usually Greek letters).  The plt font files  are  created and
modified by a separate program called PLTFNT.</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### <span id="_Binary_Data"></span>Binary Data

<span style="font-family:Arial"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">Plt
can read binary data files using the BDATA command. The binary data file
must have a short header followed by integer data values.   All integer
values are assumed to stored in the file with the least-significant byte
first. (This is the standard integer storage on the PC.)  The header
contains four two-byte integers:  (1) a magic number for identification
= 12345 decimal, (2) the number of bytes per integer value in the data 
(must be 2), (3) the number of coordinate values (x, y, z) to be
specified for each data point (must be 1, 2, or 3), and (4) the number
of data points in the file.</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span id="_Special_Characters"></span><span style="font-family: Arial;color:black;layout-grid-mode:line"> </span>

### Special Characters

<span style="font-family:Arial"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">Some
characters have special meaning in messages or labels.</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\[str\]</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Subscript str.</span> |
| <span style="font-family:Arial;layout-grid-mode:line">{str}</span> | <span style="font-family:Arial;layout-grid-mode:line">Superscript str.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">^str^</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Shift to alternate font for str.</span> |
| \|str\| | If str is null or "\*", then the current symbol  is inserted.   If str is a number (0-31), then the symbol with the corresponding number is inserted. If the number is preceded by an '\_' then a line with corresponding line type is inserted.  If the number is preceded by a '#' then a box with corresponding shade type is inserted.   Otherwise, str and the surrounding "\|" are taken literally. |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\$</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Replace "\$" in string with space.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">;</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Begin comment.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">!</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Begin comment and write comment to error output.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\c</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Insert  character  c without special meaning indicated above, where c is \[ \] { } ^  \$ \| ; ! " or \\</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\\</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Hyphen (short dash).</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\\ </span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Half space (backslash – space).</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\h</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Half back space.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\b</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Full back space.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\\</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Set “dot” position.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">\r</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Return to “dot” position.</span> |

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

### Symbols

<span style="font-family:Arial"> </span>

|  |  |  |  |  |  |
|----|----|----|----|----|----|
| *Symbol* | *Shape* | *Symbol* | *Shape* | *Symbol* | *Shape* |
| 0 | Open square | 10 | Filled square | 20 | Ray-box |
| 1 | Open circle | 11 | Filled circle | 21 | Circle-dot |
| 2 | Open triangle | 12 | Filled triangle | 22 | Happy Face |
| 3 | Open Inverted triangle | 13 | Filled Inv. triangle | 23 | Sad Face |
| 4 | Open diamond | 14 | Filled diamond | 24 | 6-pt Asterisk |
| 5 | Hourglass | 15 | Filled hourglass | 25 | Dot |
| 6 | 8-pt Asterisk | 16 | Filled pentagon | 26 | Open pentagon |
| 7 | Plus sign | 17 | Filled hexagon | 27 | Open hexagon |
| 8 | 'Picnic table' | 18 | Filled 5-pt Star | 28 | Open 5-pt Star |
| 9 | Up-pointing arrow | 19 | Filled 6-pt Star | 29 | Open 6-pt Star |

<span style="font-family:Arial"> </span>

<span style="font-family:Arial"> </span>

### <span id="_Line_Types"></span>Line Types

<span style="font-family:Arial"> </span>

|           |                                                          |
|-----------|----------------------------------------------------------|
| *Lintype* | *Description*                                            |
| 0         | Solid line                                               |
| 1         | Dotted line                                              |
| 2 to 9    | Dashed lines (dash:space ratio is appx. Lintype minus 1) |

<span style="font-family:Arial"> </span>

<span style="font-family:Arial"> </span>

### <span id="_Area_Fill_Patterns"></span>Area Fill Patterns

<span style="font-family:Arial"> </span>

|           |                                                           |
|-----------|-----------------------------------------------------------|
| *Shade*   | *Description*                                             |
| 0         | Open (unfilled) with outline                              |
| 1         | Solid (filled) with no outline (see Shdcol)               |
| 2 to 4    | Narrow cross-hatch with no outline                        |
| 5 to 10   | Narrow single-hatch with no outline                       |
| 11 to 13  | Wide cross-hatch with no outline                          |
| 14 to 19  | Wide single-hatch with no outline                         |
| 20        | Background-filled with outline (see Bgcol)                |
| 21 to 39  | Same as 1 to 19 except with outline                       |
| 40        | Gray-filled with no outline (see Shdgray)                 |
| 41 to 79  | Same as 1 to 39 except with gray background (see Shdgray) |
| 80        | Background-filled with no outline (see Bgcol)             |
| 81 to 119 | Same as 1 to 39 except with filled background (see Bgcol) |

<span style="font-family:Arial"> </span>

<span style="font-family:Arial"> </span>

### <span id="_Standard_Colors"></span>Standard Colors

<span style="font-family:Arial"> </span>

|         |               |         |               |
|---------|---------------|---------|---------------|
| *Index* | *Description* | *Index* | *Description* |
| 0       | black         | 8       | dk. gray      |
| 1       | blue          | 9       | light blue    |
| 2       | green         | 10      | light green   |
| 3       | cyan          | 11      | light cyan    |
| 4       | red           | 12      | light red     |
| 5       | magenta       | 13      | light magenta |
| 6       | brown         | 14      | yellow        |
| 7       | lt. gray      | 15      | white         |

<span style="font-family:Arial"> </span>

<span style="font-family:Arial"> </span>

### <span id="_Arithmetic_Expressions"></span>Arithmetic Expressions

<span style="font-family:Arial"> </span>

<span style="font-family:Arial">The following tables lists the operators
supported by PLT in the order of precedence (from highest to
lowest).</span>

<span style="font-family:Arial"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial">operator</span> | <span style="font-family:Arial">operation</span> |
| <span style="font-family:Arial">~</span> | <span style="font-family:Arial">logical negate</span> |
| <span style="font-family:Arial">^</span> | <span style="font-family:Arial">exponentiation</span> |
| <span style="font-family:Arial">\*   /</span> | <span style="font-family:Arial">multiplication, division</span> |
| <span style="font-family:Arial">+   -</span> | <span style="font-family:Arial">addition, subtraction</span> |
| <span style="font-family:Arial">\<   \<=   \>     \>=</span> | <span style="font-family:Arial">less than, greater than</span> |
| <span style="font-family:Arial">==   ~=</span> | <span style="font-family:Arial">equals, not equals</span> |
| <span style="font-family:Arial">&</span> | <span style="font-family:Arial">logical and</span> |
| <span style="font-family:Arial">\|</span> | <span style="font-family:Arial">logical or</span> |

<span style="font-family:Arial"> </span>

<span style="font-family:Arial">Arithmetic expressions may also include
the name of any numeric parameter, internal variable, internal function,
or single-line, user-defined macro. The value of any numeric parameter
may be specified as an arithmetic expression. When specifying a numeric
parameter, if the first character is “n” or “y”, the value is taken to
be 0 or 1, respectively. Certain numeric parameters (mhalign, mvalign,
pltype, and ticdir) give additional special meaning to the first
character.</span>

<span style="font-family:Arial"> </span>

<span style="font-family:Arial">Several string parameters (xdata, ydata,
zdata, and select) may also be specified by arithmetic expressions. The
evaluation of these expressions is deferred until data is read. Data
columns are referenced within these expressions as \$1, \$2, …, \$64.
Data rows may be conditionally included by a specifying a logical
expression for the select parameter.</span>

<span style="font-family:Arial"> </span>

### Command-Line Options

<span style="font-family:Arial"> </span>

<span style="font-family:Arial;color:black;layout-grid-mode: line">The
command-line options are:</span>

<span style="font-family:Arial;color:black;layout-grid-mode: line"> </span>

|  |  |
|----|----|
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-e</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Causes the input file to be  echoed  on  the  error output.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-cm</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Use  centimeters  instead  of  inches  as the basic unit.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-mm</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Use millimeters instead  of  inches  as  the  basic unit.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-m0</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Output  to  stdout  in  Tektronix 4663 plotter language.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-m1</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Output to stdout for Tektronix 4010 terminal.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-m2</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Output to stdout in Impress language.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-m3</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Output to stdout in HPGL graphics language.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-m4</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Output directly to a window (default).</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-m5</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Output encapsulated PostScript to stdout.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-m6</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Output CGM (computer graphics metafile) to  stdout.</span> |
| <span style="font-family:Arial;color:black;layout-grid-mode:   line">-v</span> | <span style="font-family:Arial;color:black;layout-grid-mode:   line">Print PLT program version.</span> |

<span style="font-family:Arial"> </span>

### <span id="_Whats_New?"></span>What’s New?

<span style="font-family:Arial"> </span>

<span style="font-family:Arial">Version 5.16 12-Apr-20</span>

- Cleaned up for MacOS
- <span style="font-family:Arial">Exclude Nan data</span>

<span style="font-family:Arial"> </span>

<span style="font-family:Arial">Version 4.84 7-May-07</span>

- <span style="font-family:Arial">Added keywords save and load</span>
- <span style="font-family:Arial">Added functions round, xsav, ysav, and
  zsav</span>

<span style="font-family:Arial"> </span>

<span style="font-family:Arial">Version 4.82 14-Mar-07</span>

- <span style="font-family:Arial">EPS export is rotated</span>
- <span style="font-family:Arial">STEM parameter selects stem
  plots</span>

<span style="font-family:Arial"> </span>

<span style="font-family:Arial"> </span>

</div>


## Alphabetical Index


### !

- !

### &

- &

### +

- +   -

### 0

- 0

### 1

- 1
- 11 to 13
- 14 to 19

### 2

- 2
- 2 to 4
- 2 to 9
- 20
- 21 to 39

### 3

- 3

### 4

- 4
- 40
- 41 to 79

### 5

- 5
- 5 to 10

### 6

- 6

### 7

- 7

### 8

- 8
- 80
- 81 to 119

### 9

- 9

### ;

- ;

### =

- ==   ~=

### A

- abs(x)
- ALTFNT
- ANNCOL
- ANNLWT
- ANNSIZ
- ARONUM
- AROSIZ
- AROTIP
- AROWID
- atan(x)
- atanh(x)
- AXCOL
- AXLWT

### B

- \b
- BDATA
- BGCOL

### C

- \c
- CALL
- CDEXT
- cdi(x,y,u,v)
- cdr(x,y,u,v)
- ceil(x)
- CLIP
- -cm
- cmi(x,y,u,v)
- cmr(x,y,u,v)
- cms(x,y)
- CORNER
- \$corr_xy
- cos(x)
- COUNT

### D

- DATA
- DATLIST
- \$device

### E

- -e
- EBNUM
- EBWID
- ECHO
- erf(x)
- EXIT
- exp(x)

### F

- FGCOL
- FILCOL
- FILTER
- FINISH
- floor(x)
- FNCOL

### G

- GAPSIZ
- GRDCOL
- GRDLWT
- GRDSIZ
- GRDTYPE
- GRID

### H

- \h
- HEADER

### I

- ifelse(c,x,y)
- INCLUDE
- *Index*

### K

- KEEP

### L

- LABCOL
- LABLWT
- LABSIZ
- limit(a,x,b)
- LINSIZ
- LINTYPE
- *Lintype*
- ln(x)
- LOAD
- log(x)
- \$lr_a
- \$lr_b
- \$lr_c
- \$lr_d

### M

- -m0
- -m1
- -m2
- -m3
- -m4
- -m5
- -m6
- MAGNIFY
- max(x,y,...)
- MHALIGN
- MHKEY
- MHSP
- MHXP
- min(x,y,...)
- -mm
- MSGANGLE
- MSGCOL
- MSGDAT
- MSGLWT
- MSGSIZ
- MSLANT
- MVALIGN
- MVKEY
- MVSP
- MXDAT
- MXLLC
- MYDAT
- MYLLC

### N

- \$n
- NDATA
- NEWFRAME
- NEWPAGE
- NEWRANGE
- NORM

### O

- OPENAX
- operator

### P

- PALETTE
- PLAY
- PLOT
- PLTCOL
- PLTLWT
- PLTYPE
- PRMLIST

### R

- \r
- \$random
- RANNOT
- RANSKP
- RAXIS
- RBREAK
- RCYCLE
- RESET
- RFMT
- RINT
- RLABEL
- RMAX
- RMIN
- ROTATE
- round(n)
- RPERCENT
- RSHIFT
- RTICK

### S

- SAVE
- SELECT
- select(n,...)
- SHADE
- *Shade*
- SHDCOL
- SHDGRAY
- SHDLWT
- sin(x)
- SIZFAC
- SMOOTH
- SOLID
- SORT
- SPLINE
- sqrt(x)
- STAT
- STDFNT
- STEM
- [str]
- ^str^
- {str}
- \$sum_x
- \$sum_xx
- \$sum_xy
- \$sum_y
- \$sum_yy
- SYMANG
- SYMBOL
- *Symbol*
- SYMFNT
- SYMSIZ

### T

- tan(x)
- tanh(x)
- TANNOT
- TANSKP
- TAXIS
- TBREAK
- TCYCLE
- TFMT
- TICDIR
- TICSIZ
- TINT
- TLABEL
- TMAX
- TMIN
- TPERCENT
- TSHIFT
- TTICK

### U

- UWPH

### V

- -v
- VARLIST
- VXLLC
- VYLLC

### W

- WXLEN
- WXLLC
- WYLEN
- WYLLC

### X

- \$x
- XANNOT
- XANSKP
- XAXIS
- XBREAK
- XCYCLE
- xdat(i)
- XDATA
- XFMT
- XGAIN
- XINT
- XLABEL
- XLEN
- XLLC
- XMAX
- XMIN
- XOFST
- XPERCENT
- xsav(i)
- XSHIFT
- XTICK
- \$x_max
- \$x_mean
- \$x_min
- \$x_sd

### Y

- \$y
- YANNOT
- YANSKP
- YAXIS
- YBREAK
- YCYCLE
- ydat(i)
- YDATA
- YFMT
- YGAIN
- YHOR
- YINT
- YLABEL
- YLEN
- YLLC
- YMAX
- YMIN
- YOFST
- YPERCENT
- ysav(i)
- YSHIFT
- YTICK
- \$y_max
- \$y_mean
- \$y_min
- \$y_sd

### Z

- \$z
- zdat(i)
- ZDATA
- zdev(p)
- ZGAIN
- ZOFST
- zsav(i)
- ztop(z)

### \

- \
- \$
- \*   /
- \\
- \     \>=

### ^

- ^

### ~

- ~
