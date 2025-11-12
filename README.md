LSB IMAGE STEGANOGRAPHY PROJECT:
This project implements Least Significant Bit (LSB) Image Steganography using the C programming language. 
It allows hiding secret messages inside image files by modifying the least significant bits of pixel data.
It ensures the image looks visually unchanged.
The project demonstrates efficient use of file handling, bitwise operations, pointers and command line arguments in C.

Key Features:
Hide text messages inside image files.
Extract hidden messages from stego images.
Uses bitwise operations for precise data embedding.
File handling for reading and writing BMP or similar image formats.
Simple command-line interface.

Compile the program: gcc *.c 

Run the program:
For Encoding, the Usage is:  
./a.out -e beautiful.bmp secret.txt stego.bmp(optional)

For Decoding, the Usage is:
./a.out -d stego.bmp decoded.txt(optional)
