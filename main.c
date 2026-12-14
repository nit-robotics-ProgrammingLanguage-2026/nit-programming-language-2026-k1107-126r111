#include <stdio.h>

int main(void)
{
    FILE *fp = fopen("sample.bin", "rb");
    if (fp == NULL)
    {
        printf("NG\n");
        return 0;
    }

    unsigned char buf[1024];
    int size = (int)fread(buf, sizeof(unsigned char), 1024, fp);
    fclose(fp);

    int idx;
    if (scanf("%d", &idx) != 1) return 0;
if (idx >= 0 && idx < size)
{
    printf("%02x\n", (unsigned int)buf[idx]);
}
else
{
    printf("NG\n");
}
    return 0;
}
