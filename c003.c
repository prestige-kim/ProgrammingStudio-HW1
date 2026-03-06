#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int findRoom(int persons[5]){
    int randomIdx = 0;
    int result = -1;
    int count = 0;
    
    srand(time(NULL)); // rand()가 매번 같은 난수를 생성하지 않도록

    while(1){
        randomIdx = rand() % 5; // 0~4까지의 랜덤한 난수를 뽑기

        if(persons[randomIdx] == 2){ // 방이 꽉 찬 상황인지 검토하는 조건문
            int i;
            for(i = 0 ; i < 5 ; i++){
                if(persons[i] == 2)
                    count++;
            }
            if(count == 5) // 방 전체가 꽉 찬 경우
                break;
        }


        else{
            // 랜덤으로 찾은 호실에 사람이 0명이거나 1명이면 그 호실에 학생을 넣고 방 번호를 result에 저장한다.
            persons[randomIdx]++;
            result = randomIdx;
            break;
        }
    }

    if(result >= 0)
        return result+1; // 1~5호로 리턴하기 위해서 1을 더한다
    
    else // 방이 꽉 찬 상황 >> 에러처리를 위해 -1을 리턴
        return -1;

}

void printReport(char mn[10][20], int mr[10], int mc, char wn[10][20], int wr[10], int wc){
    int i;

    printf("남학생 명단 (%d)\n", mc);
    for(i = 0 ; i < mc ; i++){
        printf("%d. %s [10%d호]\n", i+1, mn[i], mr[i]); // 이름배열(mn[])의 인덱스와 배정된 방 번호배열(mr[])의 인덱스가 같으니 같이 출력
    }

    printf("\n여학생 명단 (%d)\n", wc);
    for(i = 0 ; i < wc ; i++){
        printf("%d. %s [20%d호]\n", i+1, wn[i], wr[i]); // 이름배열(wn[])의 인덱스와 배정된 방 번호배열(wr[])의 인덱스가 같으니 같이 출력
    }

    printf("\n호실별 배정 명단\n");
    for(i = 0 ; i < 5 ; i++){
        printf("10%d호: ", i+1);

        int j;
        for(j = 0 ; j < mc ; j++){ // 배정된 남학생 수만큼 반복문을 돌려서 101~105호실과 배정된 방 번호가 같으면 그 인덱스로 이름배열에서 이름 출력 
            if(mr[j] == i+1)
                printf("%s ", mn[j]);
        }
        printf("\n");
    }

    for(i = 0 ; i < 5 ; i++){
        printf("20%d호: ", i+1);

        int j;
        for(j = 0 ; j < wc ; j++){ // 배정된 여학생 수만큼 반복문을 돌려서 201~205호실과 배정된 방 번호가 같으면 그 인덱스로 이름배열에서 이름 출력
            if(wr[j] == i+1)
                printf("%s ", wn[j]);
        }
        printf("\n");
    }
}

int main(){

    printf("====================================\n");
    printf("생활관 호실 배정 프로그램\n");
    printf("====================================\n");

    char mn[10][20]; // 남학생 이름 배열
    int mr[10], mc = 0; // 남학생 배정된 호실번호 배열, 등록된 남학생 수

    char wn[10][20]; // 여학생 이름 배열
    int wr[10], wc = 0; // 여학생 배정된 호실번호 배열, 등록된 여학생 수

    int mPersons[5] = {0, }; // 5개 호실 내에 이미 배정된 사람의 숫자 배열 (1층 - 남학생)
    int wPersons[5] = {0, }; // 5개 호실 내에 이미 배정된 사람의 숫자 배열 (2층 - 여학생)

    int menu; // 메뉴 선택 변수

    int checkError = -1;

    while(1){
        printf("메뉴 : 1.남학생 등록 2.여학생 등록 0.종료 > ");
        scanf("%d", &menu);

        if(menu == 1){
            printf("학생 이름은? > ");
            scanf(" %s", mn[mc]);

            mr[mc] = findRoom(mPersons); // 배정된 방 번호를 mr[]에 저장

            if(mr[mc] == -1){ // 방이 꽉 찬 경우에 -1을 리턴하니 검사
                printf("등록인원이 초과되었습니다! 프로그램을 종료합니다.\n");
                checkError = 1; // 예외처리를 위해 변수 업데이트하고 while문 탈출
                break; 
            }

            printf("%s 학생 10%d호실 배정되었습니다.\n", mn[mc], mr[mc]);
            mc++;
        }
        else if(menu == 2){
            printf("학생 이름은? > ");
            scanf(" %s", wn[wc]);


            wr[wc] = findRoom(wPersons);

            if(wr[wc] == -1){  // 방이 꽉 찬 경우에 -1을 리턴하니 검사
                printf("등록인원이 초과되었습니다! 프로그램을 종료합니다.\n");
                checkError = 1; // 예외처리를 위해 변수 업데이트하고 while문 탈출
                break;
            }

            printf("%s 학생 20%d호실 배정되었습니다.\n", wn[wc], wr[wc]);
            wc++;
        }
        else{
            break;
        }
    }

    if(checkError != 1){ // 에러인 상황이 아닌 경우에 결과 출력
        printf("====================================\n");
        printf("생활관 호실 배정 결과는 다음과 같습니다.\n");
        printf("====================================\n");

        printReport(mn, mr, mc, wn, wr, wc);
    }

    return 0;
}