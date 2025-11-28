#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char* argv[])
{
    int keylen;
    srand(time(NULL));

    // check usage & args
    if (argc < 2)
    {
        fprintf(stderr, "USAGE: %s keylength\n", argv[0]);
        exit(1);
    }
    else if ((keylen = atoi(argv[1])) == 0)
    {
        fprintf(stderr, "Please enter an integer for argument\n");
        exit(1);
    }

    // create an array of keylen+1 random chars
    char key[keylen + 1];
    key[keylen] = '\n';

    for (int i = 0; i < keylen; i++)
    {
        int randnum = (rand() % 27);
        key[i] = (randnum == 26) ? ' ' : (char)(randnum + 65);
    }

    printf("%.*s", keylen + 1, key);
}
