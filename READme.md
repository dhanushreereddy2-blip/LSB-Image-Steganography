🔐 LSB Image Steganography (C)

This project implements Least Significant Bit (LSB) Image Steganography in C to hide and retrieve secret messages inside images without visibly altering them.

📌 Description

LSB steganography works by modifying the least significant bits of pixel values in an image to embed hidden data. Since these changes are very small, the visual quality of the image remains almost unchanged, making it an effective method for secure and covert communication.

⭐ Features

- 🔒 Encode secret message into an image
- 🔓 Decode hidden message from stego image
- 🖼️ Supports BMP (lossless format)
- ⚡ Fast and efficient implementation in C
- 💻 Command-line interface

🛠️ Technologies Used

- C Programming Language
- File Handling (fopen, fread, fwrite)
- Bitwise Operations
- Makefile (for compilation)


📂 Project Structure

LSB-Image-Steganography

- Source files:
- ├── main.c 
- ├── encode.c   
- └── decode.c 

- Header files: 
- ├── encode.h 
- ├── decode.h   
- ├── common.h   
- └── types.h

- Input:  
- └── beautiful.bmp 

- Output:    
- └── stego.bmp

- Data:
- ├── secret.txt  
- └── decoded.txt


⚙️ How It Works

- The input image is read byte by byte
- Each byte contains pixel data (RGB values)
- The Least Significant Bit (LSB) of each byte is replaced with bits of the secret message
- A new image (stego image) is generated with embedded data
- During decoding, LSBs are extracted and reconstructed into the original message
