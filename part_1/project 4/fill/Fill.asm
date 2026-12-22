// This file is part of www.nand2tetris.org
// and the book "The Elements of Computing Systems"
// by Nisan and Schocken, MIT Press.
// File name: projects/4/Fill.asm

// Runs an infinite loop that listens to the keyboard input. 
// When a key is pressed (any key), the program blackens the screen,
// i.e. writes "black" in every pixel. When no key is pressed, 
// the screen should be cleared.

// KBD = predefined symbol for RAM[24576], (16384–24575) is for the SCREEN

(LOOP)

@16384
D=A
@i
M=D

@24575
D=A
@n
M=D

@24576
D=M

@SCREEN_OFF
D;JEQ

(SCREEN_ON)
@i
A=M
M=-1
@i
M=M+1
D=M
@n
D=M-D
@SCREEN_ON
D;JGE

@LOOP
0;JMP

@16384
D=A
@i
M=D

@24575
D=A
@n
M=D

(SCREEN_OFF)
@i
A=M
M=0
@i
M=M+1
D=M
@n
D=M-D
@SCREEN_OFF
D;JGE

@LOOP
0;JMP
