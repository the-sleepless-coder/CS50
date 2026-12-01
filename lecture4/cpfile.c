#include <stdio.h>
#include <stdint.h>

// define byte as unsigned 8 bits
typedef uint8_t BYTE;

int main(int argc, char *argv[])
{
    // .cpfile src dest

    // copy a file to another directory

    // cp source destination
    // treat all the data s 0,1s
    // src write buffer, write buffer
    FILE *src = fopen(argv[1],"rb");
    FILE *dst = fopen(argv[2], "wb");

    BYTE b;

    // 소스 파일에 대한 데이터를 바이트 단위로 읽고, 
    // 도착 경로에 데이터를 복사한다.
    while(fread(&b, sizeof(b), 1, src) != 0)
    {
        fwrite(&b, sizeof(b), 1, dst);
    }

    fclose(dst);
    fclose(src);

}