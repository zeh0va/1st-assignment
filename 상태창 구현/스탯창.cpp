#include <iostream>
using namespace std; // std:: 생략 후 cout, cin 바로 쓰기 위함

// 전역 변수 선언 (어디에서든 접근이 가능함)
int stats[4] = { 0 };  // [0]=HP [1]=MP [2]=공격력, [3]=방어력
int HPPotion = 0; // HP 포션 개수
int MPPotion = 0; // MP 포션 개수

// 함수 정의 (포션 개수에 대한 함수)
// 포인터를 활용하여 호출한 쪽 변수에 값을 직접 넣어준다
void setPotion(int count, int* p_HPPotion, int* p_MPPotion) {
    *p_HPPotion = count; // 포인터를 통해서 원래 변수에 접근한다
    *p_MPPotion = count;
}


// 메인 함수 (프로그램 시작)
int main()
{
    // HP와 MP 입력받기
    while (1) // 무한 반복 -> 조건이 충족되면 break로 탈출
    {
        cout << "HP와 MP를 입력해주세요: ";
        cin >> stats[0] >> stats[1]; //배열로 관리 (stats[0]=HP, stats[1]=MP)

        if (stats[0] > 50 && stats[1] > 50) {
            break; //조건충족 -> 반복문 탈출
        }
        cout << "HP나 MP의 값이 너무 작습니다. 다시 입력해주세요." << endl;
    }

    //공격력 방어력 입력받기
    while (1)
    {
        cout << "공격력과 방어력을 입력해주세요: ";
        cin >> stats[2] >> stats[3];

        if (stats[2] > 0 && stats[3] > 0)
        {
            break; //조건충족 -> 반복문 탈출
        }
        cout << "공격력이나 방어력의 값이 너무 작습니다. 다시 입력해주세요." << endl;
    }

    int choice = 0; // 메뉴 선택 번호

    //포션 지급 (함수 호출)
    setPotion(5, &HPPotion, &MPPotion);

    cout << "* 포션이 지급되었습니다. (HP, MP 포션 각 5개)" << endl;
    cout << "=============================================" << endl;
    cout << "<스탯 관리 시스템>" << endl;

    // 사용자가 종료를 선택할 때까지 반복
    while (1)
    {
        //현재 상태 출력
        cout << "\n1. HP 회복 2. MP 회복 3. HP 강화 4. MP 강화" << endl;
        cout << "5. 공격 스킬 6. 필살기 7. 프로그램 종료" << endl;
        cout << "현재 상태: HP(" << stats[0] << ") / MP(" << stats[1]
            << ") / 공격력(" << stats[2] << ") / 방어력(" << stats[3] << ")" << endl;
        cout << "남은 포션: HP(" << HPPotion << "개), MP(" << MPPotion << "개)" << endl;
        cout << "번호를 선택해주세요: ";
        cin >> choice;

        // 7번 - 프로그램 종료
        if (choice == 7) {
            cout << "프로그램을 종료합니다." << endl;
            break;
        }

        // 입력된 번호(choice)에 따라 동작 분기
        switch (choice)
        {
        case 1: // HP 회복
            if (HPPotion <= 0) { //포션이 없으면
                cout << "포션이 부족합니다." << endl;
                continue; //아래 실행 건너뛰고 다음 루프로 이동
            }
            stats[0] += 20; // HP +20
            HPPotion--; // 포션 1개 소모
            cout << "* HP가 20 회복되었습니다. 포션이 1개 차감됩니다." << endl;
            cout << "현재 HP: " << stats[0] << endl;
            cout << "남은 포션 수: " << HPPotion << endl;
            break;

        case 2: // MP 회복
            if (MPPotion <= 0) {
                cout << "포션이 부족합니다." << endl;
                continue;
            }
            stats[1] += 20; // MP +20
            MPPotion--;
            cout << "* MP가 20 회복되었습니다. 포션이 1개 차감됩니다." << endl;
            cout << "현재 MP: " << stats[1] << endl;
            cout << "남은 포션 수: " << MPPotion << endl;
            break;

        case 3: // HP 강화
            stats[0] *= 2; // HP 2배
            cout << "* HP가 2배로 강화되었습니다. 현재 HP: " << stats[0] << endl;
            break;

        case 4: // MP 강화
            stats[1] *= 2; // MP 2배
            cout << "* MP가 2배로 강화되었습니다. 현재 MP: " << stats[1] << endl;
            break;

        case 5: // 공격 스킬
            if (stats[1] >= 50) {
                stats[1] -= 50; // MP 50 소모
                cout << "공격 스킬 사용! MP 50이 차감되었습니다. 현재 MP: " << stats[1] << endl;
            }
            else {
                cout << "MP가 부족합니다." << endl;
            }
            break;

        case 6: // 필살기
            if (stats[1] >= 100) {
                stats[1] -= 100; // MP 100 소모
                cout << "필살기 사용! MP 100이 차감되었습니다. 현재 MP: " << stats[1] << endl;
            }
            else {
                cout << "MP가 부족합니다." << endl;
            }
            break;

        default: //1부터 7 이외의 다른 숫자 입력했을 시
            cout << "잘못된 번호입니다. 다시 입력해주세요." << endl;
            break;
        }
    }

    return 0; // 프로그램 정상 종료
}