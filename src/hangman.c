#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 200        /* 저장할 수 있는 최대 단어 수 */
#define MAX_LEN   32         /* 단어 한 개의 최대 길이(널 문자 포함) */
#define MAX_WRONG 6          /* 틀릴 수 있는 최대 횟수 */

/* 파일에서 단어를 읽어 words 배열에 저장. 읽은 개수를 반환 */
int load_words(const char *path, char words[][MAX_LEN]) {
    FILE *fp = fopen(path, "r");
    if (fp == NULL) return 0;          /* 파일이 없으면 0개 */

    int count = 0;
    char line[MAX_LEN];
    /* 최대 개수에 도달하거나 파일 끝에 닿을 때까지 한 줄씩 읽기 */
    while (count < MAX_WORDS && fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';   /* 줄바꿈 문자(\r, \n) 제거 */
        if (line[0] == '\0') continue;        /* 빈 줄 무시 */
        /* 단어의 모든 알파벳을 소문자로 통일 */
        for (int i = 0; line[i]; i++) line[i] = tolower((unsigned char)line[i]);
        strcpy(words[count++], line);         /* 배열에 단어 저장 후 개수 증가 */
    }
    fclose(fp);
    return count;
}

/* 틀린 횟수(0~6)에 따라 행맨 그림 출력 */
void draw_hangman(int wrong) {
    printf("\n  +---+\n");
    printf("  |   %c\n", wrong >= 1 ? 'O' : ' ');          /* 1회 오답: 머리 */
    printf("  |  %c%c%c\n",
           wrong >= 3 ? '/' : ' ',                         /* 3회 오답: 왼팔 */
           wrong >= 2 ? '|' : ' ',                         /* 2회 오답: 몸통 */
           wrong >= 4 ? '\\' : ' ');                       /* 4회 오답: 오른팔 */
    printf("  |  %c %c\n",
           wrong >= 5 ? '/' : ' ',                         /* 5회 오답: 왼다리 */
           wrong >= 6 ? '\\' : ' ');                       /* 6회 오답: 오른다리 */
    printf("  |\n=====\n");
}

/* 한 판 진행. 성공하면 1, 실패하면 0 반환. 획득 점수는 *gained에 저장 */
int play_round(const char *word, int streak, int *gained) {
    int len = strlen(word);         /* 정답 단어 길이 */
    char display[MAX_LEN];          /* 화면에 보여줄 "_ _ a _" */
    char guessed[26] = {0};         /* 이미 입력한 알파벳 기록(a~z) */
    int wrong = 0, found = 0;       /* 틀린 횟수, 맞힌 글자 수 */

    /* 화면 표시용 배열을 '_'로 초기화하고 문자열 끝을 표시 */
    memset(display, '_', len);
    display[len] = '\0';

    /* 기회가 남아 있고 아직 모든 글자를 맞히지 못한 동안 반복 */
    while (wrong < MAX_WRONG && found < len) {
        draw_hangman(wrong);        /* 현재 오답 횟수에 맞는 행맨 그림 출력 */

        /* 현재까지 맞힌 글자 상태 출력 */
        printf("\n단어: ");
        for (int i = 0; i < len; i++) printf("%c ", display[i]);

        /* 지금까지 입력한 알파벳 목록 출력 */
        printf("\n입력한 글자: ");
        for (int i = 0; i < 26; i++)
            if (guessed[i]) printf("%c ", 'a' + i);
        printf("\n남은 기회: %d\n알파벳 한 글자 입력: ", MAX_WRONG - wrong);

        /* 한 줄 입력을 받아 첫 글자를 소문자로 변환 */
        char line[64];
        if (fgets(line, sizeof(line), stdin) == NULL) return 0;
	        if (strchr(line, '\n') == NULL) {   /* 입력이 너무 길면 남은 글자를 버림 */
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) { }
        }

	if (strlen(line) > 2) { printf(">> 한 글자만 입력하세요.\n"); continue; }
        char c = tolower((unsigned char)line[0]);

        /* 알파벳이 아니거나 중복 입력이면 안내 후 재입력 */
        if (!isalpha((unsigned char)c)) { printf(">> 알파벳만 입력하세요.\n"); continue; }
        if (guessed[c - 'a'])           { printf(">> 이미 입력한 글자입니다.\n"); continue; }
        guessed[c - 'a'] = 1;           /* 입력한 알파벳 기록 */

        /* 정답 단어 내 일치 여부 확인 및 화면 갱신 */
        int hit = 0;
        for (int i = 0; i < len; i++) {
            if (word[i] == c) { display[i] = c; found++; hit = 1; }
        }
        if (hit) printf(">> 맞았습니다!\n");
        else { wrong++; printf(">> 틀렸습니다.\n"); }
    }

    /* 모든 글자를 맞혔을 때 점수 계산 후 성공(1) 반환 */
    if (found == len) {
        /* 점수 정책: 기본 100 + 남은 기회*20 + 연속 성공 보너스(연속 횟수*10) */
        *gained = 100 + (MAX_WRONG - wrong) * 20 + streak * 10;
        return 1;
    }

    /* 기회 소진으로 실패한 경우 최종 그림 출력 후 실패(0) 반환 */
    draw_hangman(wrong);
    return 0;
}

/* 최고 점수를 파일에서 읽어 온다. 파일이 없거나 숫자를 못 읽으면 0을 반환 */
int load_highscore(void) {
    FILE *fp = fopen("data/highscore.txt", "r");
    int best = 0;

    if (fp == NULL) return 0;                      /* 파일이 없으면 0점 */
    if (fscanf(fp, "%d", &best) != 1) best = 0;    /* 숫자를 못 읽으면 0점 */
    fclose(fp);
    return best;
}

/* 최고 점수를 파일에 저장한다 (기존 내용은 덮어씀) */
void save_highscore(int score) {
    FILE *fp = fopen("data/highscore.txt", "w");

    if (fp == NULL) return;                        /* 저장에 실패하면 조용히 넘어감 */
    fprintf(fp, "%d\n", score);
    fclose(fp);
}

int main(void) {
    /* 단어를 저장할 배열을 정적 할당하고 단어 파일 로드 */
    static char words[MAX_WORDS][MAX_LEN];
    int n = load_words("data/words.txt", words);
    if (n == 0) {
        printf("data/words.txt를 읽을 수 없습니다. 프로젝트 폴더에서 실행했는지 확인하세요.\n");
        return 1;
    }
    srand((unsigned)time(NULL));    /* 현재 시각 기준으로 난수 시드 초기화 */

    char answer[16];
    /* 실패할 때까지 연속 진행 후 재시작 여부를 묻는 루프 */
    do {
        int wins = 0, total_score = 0;
	int used[MAX_WORDS] = {0};   /* 단어별 출제 여부 (0: 아직 안 나옴, 1: 이미 나옴) */
        int used_count = 0;          /* 이번 게임에서 지금까지 출제된 단어 수 */

        printf("\n===== HANGMAN 시작! 실패할 때까지 계속됩니다 =====\n");
        while (1) {                                   /* 실패 전까지 자동 반복 */
	            /* 모든 단어를 한 번씩 출제했으면 출제 기록을 초기화 */
            if (used_count == n) {
                memset(used, 0, sizeof(used));
                used_count = 0;
            }

            /* 아직 나오지 않은 단어가 뽑힐 때까지 다시 뽑기 */
            int idx;
            do {
                idx = rand() % n;
            } while (used[idx]);
            used[idx] = 1;               /* 뽑힌 단어를 출제 완료로 표시 */
            used_count++;

            const char *word = words[idx];   /* 무작위 단어 선택 (중복 없음) */

            int gained = 0;

            if (play_round(word, wins, &gained)) {
                wins++;                               /* 연속 성공 횟수 증가 */
                total_score += gained;                /* 누적 점수 반영 */
                printf("\n*** 성공! +%d점 (누적 %d점) ***\n", gained, total_score);
            } else {
                printf("\n*** 실패! 정답은 '%s' 였습니다. ***\n", word);
                break;                                /* 실패 시 현재 연승 종료 */
            }
        }

        /* 한 세션의 결과 출력 */
        printf("\n===== 게임 결과 =====\n");
        printf("성공한 게임 수: %d\n최종 점수: %d\n", wins, total_score);

        /* 최고 점수 비교 및 저장 */
        int best = load_highscore();
        if (total_score > best) {
            best = total_score;
            save_highscore(best);
            printf("*** 새로운 최고 점수입니다! ***\n");
        }
        printf("최고 점수: %d\n", best);

        /* 'y'를 입력하면 처음부터 다시 시작 */
        printf("\n게임을 계속하시겠습니까? (y/n): ");
        if (fgets(answer, sizeof(answer), stdin) == NULL) break;
    } while (tolower((unsigned char)answer[0]) == 'y');

    printf("플레이해 주셔서 감사합니다!\n");
    return 0;
}
