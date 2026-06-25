#include <stdio.h>
#include <string.h>

#define MAXLINE 1000
#define OUTNAME "sorted.txt"

void filecomp(FILE *fp1, FILE *fp2);
void filesort(FILE *fp);
void writefile(int i);
void qsort(char *lines[], int low, int high);
void swap(char *lines[], int i, int j);
/* Sort argument file into sorted.txt*/
int main(int argc, char *argv[]) {


    if (argc == 1) { /* reading from stdin; no file as an argument.  */
        filesort(stdin);
        return 0;
    }

    FILE *fp;

    if (argc != 2) {
        fprintf(stderr, "comp: need two file names\n");
        return 1;
    }else {
        if ((fp = fopen(*++argv, "r")) == NULL) {
            fprintf(stderr, "comp: can't open %s\n", *argv);
            return 1;
        }
    }

    filesort(fp);

    return 0;
}
char *lines[MAXLINE];
char ALLOCBUF[MAXLINE * MAXLINE];
char *p = ALLOCBUF;

void filesort(FILE *fp) {
    char line[MAXLINE];
    int i = 0;

    while (fgets(line, MAXLINE, fp) != NULL) {
        strcpy(p, line);
        lines[i++] = p;
        p = p + strlen(line);
        *p++ = '\0';
    }

    qsort(lines, 0, i-1);
    writefile(i);
}

void qsort(char *lines[], int low,int high) {
    if (low >= high)
        return;

    int last = low;
    for (int i = low; i <= high; i++) {
        if (strcmp(lines[i], lines[low]) < 0) {
            swap(lines, ++last, i);
        }
    }

    swap(lines, last, low);
    qsort(lines, low, last-1);
    qsort(lines, last+1, high);
}
void swap(char *lines[], int i, int j) {
    char *tmp = lines[i];
    lines[i] = lines[j];
    lines[j] = tmp;
};

void writefile(int nlines) {
    FILE *fpout = fopen(OUTNAME, "w");
    for (int i = 0; nlines--; i++) {
        fputs(lines[i], fpout);
    }
    fputs("\nGG", fpout);
    fclose(fpout);
}

void filecomp(FILE *fp1, FILE *fp2) {
    char line1[MAXLINE];
    char line2[MAXLINE];
    char *lp1, *lp2;

    do {
        lp1 = fgets(line1, MAXLINE, fp1);
        lp2 = fgets(line2, MAXLINE, fp2);
        if (lp1 == line1 && lp2 == line2) {
            if (strcmp(line1, line2) != 0) {
                printf("first difference in line\n%s\n", line1);
                lp1 = lp2 = NULL;
            }
        }else if (lp1 != line1 && lp2 == line2) {
            printf("end of first file at line\n%s\n", line2);
        }else if (lp1 == line1 && lp2 != line2) {
            printf("end of second file at line\n%s\n", line1);
        }
    }while (lp1 == line1 && lp2 == line2);
}

int getline(char *line,int lim) {

    if (fgets(line, lim, stdin) == NULL)
        return 0;
    else {
        return strlen(line);
    }
}












