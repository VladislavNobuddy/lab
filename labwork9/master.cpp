#include <iostream>
#include <string>
#include <cstdlib>
#include <iomanip>
#include <windows.h>

using namespace std;

struct STUDENT {
    string name;
    int group;
    int mark[5];
};

const string NAME[10] = {
        "Александр Иванов",
        "Елена Смирнова",
        "Дмитрий Кузнецов",
        "Анна Попова",
        "Максим Васильев",
        "Ольга Петрова",
        "Сергей Соколов",
        "Наталья Михайлова",
        "Андрей Новиков",
        "Татьяна Фёдорова"
};

const int MAX_SIZE{ 100 };

void sortByGroup(STUDENT arr[], int amount) {
    for (int i{ 0 }; i < amount - 1; i++) {
        for (int j{ i + 1 }; j < amount; j++) {
            if (arr[j].group < arr[i].group) {
                STUDENT temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

void sortByFailures(int groupFailures[], int groups[], int groupCount) {
	for (int i{ 0 }; i < groupCount - 1; i++) {
		for (int j{ i + 1 }; j < groupCount; j++) {
			if (groupFailures[j] > groupFailures[i]) {
				int tempFailures = groupFailures[i];
				groupFailures[i] = groupFailures[j];
				groupFailures[j] = tempFailures;
				int tempGroup = groups[i];
				groups[i] = groups[j];
				groups[j] = tempGroup;
			}
		}
	}
}


float average(STUDENT st) {
    float sum{ 0 };

    for (int i{ 0 }; i < 5; i++) {
        sum += st.mark[i];
    }

    return sum / 5;
};

int getGroupAmount(STUDENT arr[], int amount, int groups[]) {
    int count{ 0 };

    for (int i{ 0 }; i < amount; i++) {
        bool flag{ false };

        for (int j{ 0 }; j < count; j++) {
            if (groups[j] == arr[i].group) {
                flag = true;
                break;
            }
        }

        if (!flag) {
            groups[count] = arr[i].group;
            count++;
        }
    }

    return count;
}

int getStudentAmountByGroup(STUDENT arr[], int amount, int group) {
	int count{ 0 };
	for (int i{ 0 }; i < amount; i++) {
		if (arr[i].group == group) {
			count++;
		}
	}
	return count;
}

int getFirstStudentIndexByGroup(STUDENT arr[], int amount, int group) {
	for (int i{ 0 }; i < amount; i++) {
		if (arr[i].group == group) {
			return i;
		}
	}
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int amount{ 1 };
    std::cout << "Введите количество структур STUDENT: ";
    std::cin >> amount;

    STUDENT faculty[MAX_SIZE];

    for (int i{ 0 }; i < amount; i++) {
        STUDENT st;
        st.name = NAME[rand() % 10]; // rand() % 10 = индекс от 0 до 9, ведь rand выдает большое псевдослучайное число
        st.group = 6300 + rand() % 100;

        std::cout << "Введите 5 оценок для студента № " << i + 1 << ": " << endl;
        for (int j{ 0 }; j < 5; j++) {
            std::cin >> st.mark[j];
        }
        
        faculty[i] = st;
    }

    sortByGroup(faculty, amount);

    std::cout << "Таблица студентов со средним баллом больше 4" << endl;
    cout << "Имя студента" << string(26, ' ') << "Группа студента" << endl; //суммарно 38 символов на имя с фамилией

    bool flag{ false };

    for (int i{ 0 }; i < amount; i++) {
        if (average(faculty[i]) > 4.0) {
            flag = true; // утверждаем, что вывод был

            cout << faculty[i].name;

            int letters{ 0 };
            for (int k{ 0 }; faculty[i].name[k] != '\0'; k++) {
                if (faculty[i].name[k] >= -64) letters++; // считаем буквы, а не байты
            }

            for (int k{ letters }; k < 38; k++) cout << ' '; // добавляем нужно число пробелов для выравнивания
            cout << faculty[i].group << endl;
        }
    }

    if (!flag) {
        cout << "Студентов со средним баллом больше 4 нет" << endl;
    }

    int groups[MAX_SIZE];
	int groupsFailures[MAX_SIZE];
    int groupCount = getGroupAmount(faculty, amount, groups);
    
    
        
    for (int i{ 0 }; i < groupCount; i++) {
        int count{ 0 };
        for (int j{ 0 }; j < getStudentAmountByGroup(faculty, amount, groups[i]); j++) {
            for (int k{ 0 }; k < 5; k++) {
                if (faculty[getFirstStudentIndexByGroup(faculty, amount, groups[i]) + j].mark[k] <= 2) {
                    count++;
                    break;
                }
            }
        }
        groupsFailures[i] = count;
    }

	sortByFailures(groupsFailures, groups, groupCount);

    std::cout << "Таблица групп по количеству двоечников" << endl;
    cout << "Группа" << string(4, ' ') << "Количество студентов" << string(5, ' ') << "Количество двоечников" << endl; //суммарно 10 символов на группу, 25 на количество студентов

    for (int i{ 0 }; i < groupCount; i++) {
        cout << groups[i] << string(6, ' ') << getStudentAmountByGroup(faculty, amount, groups[i]) << string(24, ' ') << groupsFailures[i] << endl;
    }


	return 0;
}

