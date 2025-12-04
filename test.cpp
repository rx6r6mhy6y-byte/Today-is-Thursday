#include <stdio.h>      //PRINTF, scanf를 사용하기 위해서 헤더 추가
#include <stdlib.h>    // rand, srand를 사용하기 위해서 헤더 추가
#include <time.h>   // time 함수를 사용하기 위해서 헤더 추가

int main(void)      //프로그램을 실행하는 main 함수
{                   //메인함수의 시작
    int ball[3]; // 3개의 난수 저장 배열
    srand(time(NULL)); // 난수 초기화
    // 중복 없는 3자리 난수 생성
    do {
        ball[0] = rand() % 10; // 0~9 사이 정수 생성 후 ball[0]에 저장
        ball[1] = rand() % 10; // 0~9 사이 정수 생성 후 ball[1]에 저장
        ball[2] = rand() % 10; // 0~9 사이 정수 생성 후 ball[2]에 저장
    } while (ball[0] == ball[1] || ball[0] == ball[2] || ball[1] == ball[2]);
 // 세 숫자 중 서로 같은 숫자가 있으면 다시 생성
    //printf("baseball : %d %d %d\n", ball[0], ball[1], ball[2]); // 정답 확인용(테스트시만)

    int input[3]; // 사용자 입력값 저장
    int strike_count = 0 ; // 같은 위치 + 같은 숫자 개수
    int ball_count = 0 ; // 다른 위치 + 같은 숫자 개수
    int out_count = 0; // 일치하는 숫자가 없는 개수
    int try_count = 0; // 시도 횟수

    clock_t start, end; // 시간 측정을 위한 변수
    start = clock(); // 게임 시작 시간 기록

    while (1) { // 정답을 맞출 때까지 반복
        printf("\n숫자 3개를 입력하세요 (공백으로 구분): "); // 사용자에게 입력을 요청
        scanf("%d %d %d", &input[0], &input[1], &input[2]); // 사용자 입력을 배열에 저장

        strike_count = 0; // 반복 때마다 strike 개수 초기화
        ball_count = 0; // 반복 때마다 ball 개수 초기화

        // strike, ball 판정
        for (int i = 0; i < 3; i++) {  // 0~2 인덱스를 검사하는 반복문
            if (input[i] == ball[i]) {  // 입력 숫자와 위치가 모두 같은 경우
                strike_count++;  // strike 개수 증가
            } else if (input[i] == ball[(i+1)%3] || input[i] == ball[(i+2)%3]) { // 해당 숫자가 배열 다른 위치에 존재하는 경우
                ball_count++; //Ball 개수 증가
            }
        }

        out_count = 3 - (strike_count + ball_count); // Strike도 Ball도 아닌 경우 Out으로 계산
        
        try_count++; // 시도 횟수 증가

        if (strike_count == 3) { // 3Strike → 정답 맞춤
            end = clock(); // 게임 종료 시간 기록            
            double elapsed_sec = (double)(end - start) / CLOCKS_PER_SEC; // 시작~종료 시간 차이를 초 단위로 변환
            printf("Home Run! %d번 만에 맞췄습니다!\n", try_count); // 정답 메시지 + 시도 횟수 출력
            printf("%f 초 시간이 걸렸습니다.\n", elapsed_sec); // 걸린 시간 출력
            break; // 게임 종료 → while 루프 탈출
        } else {
            printf("%d Strike, %d Ball, %d Out\n", strike_count, ball_count, out_count); // 정답이 아닐 경우 결과 출력 후 다시 입력 받기
        }
    }
    return 0; // 프로그램 정상 종료
} // main 함수 종료 블록
