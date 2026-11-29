#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 200
#define MAX_LEN   32
#define MAX_WRONG 6          /* 틀릴 수 있는 횟수 */

/* 파일에서 단어를 읽어 words 배열에 저장. 읽은 개수를 반환 */
int load_words(const char *path, char words[][MAX_LEN]) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) return 0;          /* 파일이 없으면 0개 */

    int count = 0;
    char line[MAX_LEN];
    while (count < MAX_WORDS && fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';   /* 줄바꿈 제거 */
        if (line[0] == '\0') continue;        /* 빈 줄 무시 */
        for (int i = 0; line[i]; i++) line[i] = tolower((unsigned char)line[i]);
        strcpy(words[count++], line);
    }
    fclose(fp);
    return count;
}
/* 틀린 횟수(0~6)에 따라 행맨 그림 출력 */
void draw_hangman(int wrong) {
    printf("\n  +---+\n");
    printf("  |   %c\n", wrong >= 1 ? 'O' : ' ');
    printf("  |  %c%c%c\n",
           wrong >= 3 ? '/' : ' ',
           wrong >= 2 ? '|' : ' ',
           wrong >= 4 ? '\\' : ' ');
    printf("  |  %c %c\n",
           wrong >= 5 ? '/' : ' ',
           wrong >= 6 ? '\\' : ' ');
    printf("  |\n=====\n");
}
int main(void) {
    for (int i = 0; i <= MAX_WRONG; i++) {
        printf("틀린 횟수: %d", i);
        draw_hangman(i);
    }
    return 0;
}



