#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"

int main(void)
{
    Team me = { "내 팀", { 0 }, 0, 0, 1 };
    Team com = { "컴퓨터", { 0 }, 0, 0, 1 };
    int innings;
    int i;
    int last;
    int done = 0;

    srand((unsigned int)time(NULL));

    printf("텍스트 야구 게임\n");
    printf("스트라이크존 번호 (0번은 볼)\n");
    print_zone(-1, -1);
    printf("\n몇 이닝 할까요? (1~9): ");
    innings = read_number(1, MAX_INNINGS);

    for (i = 0; i < innings; i++) {
        last = 0;
        if (i == innings - 1) {
            last = 1;   
        }

        // 초 (내가 공격)
        printf("\n%d회 초\n", i + 1);
        play_half(&me, &com, i, 1, 0);

        
        if (last == 1 && com.runs > me.runs) {
            com.score[i] = -1;
            done = i + 1;
            break;
        }

        // 말 (컴퓨터 공격)
        printf("\n%d회 말\n", i + 1);
        play_half(&com, &me, i, 0, last);
        done = i + 1;
        print_scoreboard(&me, &com, innings, done);
    }

    printf("\n경기 끝\n");
    print_scoreboard(&me, &com, innings, done);
    if (me.runs > com.runs) {
        printf("%d : %d 내 팀 승리!\n", me.runs, com.runs);
    }
    else if (me.runs < com.runs) {
        printf("%d : %d 컴퓨터 승리\n", me.runs, com.runs);
    }
    else {
        printf("%d : %d 무승부\n", me.runs, com.runs);
    }
    return 0;
}



void play_half(Team* bat, Team* field, int inning, int user_bats, int last)
{
    Situation s = { 0, 0, 0, { 0, 0, 0 } };
    int runs = 0;
    int r;
    int scored;
    int k;

    while (s.outs < 3) {
        r = play_at_bat(bat, &s, user_bats);
        scored = 0;

        if (r == OUT) {

            if (s.strike < 3) {
                k = rand() % 3;
                if (k == 0) {
                    printf("  땅볼 아웃\n");
                }
                else if (k == 1) {
                    printf("  뜬공 아웃\n");
                }
                else {
                    printf("  직선타 아웃\n");
                }
            }
            s.outs++;
        }
        else if (r == WALK) {
            printf("  볼넷\n");
            scored = walk(&s);
        }
        else {
            if (r == HOMERUN) {
                printf("  홈런!!\n");
            }
            else if (r == TRIPLE) {
                printf("  3루타!\n");
            }
            else if (r == DOUBLE) {
                printf("  2루타!\n");
            }
            else {
                printf("  안타!\n");
            }
            bat->hits++;
            scored = run_bases(&s, r);
        }

        if (scored > 0) {
            printf("  %d점 득점\n", scored);
            runs = runs + scored;
            bat->runs = bat->runs + scored;
        }

        bat->batter++;
        if (bat->batter > 9) {
            bat->batter = 1;
        }

        //끝내기
        if (last == 1 && bat->runs > field->runs) {
            printf("\n끝내기! %s 승리\n", bat->name);
            break;
        }
        if (s.outs < 3) {
            print_bases(&s);
        }
    }

    bat->score[inning] = runs;
    printf("%s %d점\n", bat->name, runs);
}