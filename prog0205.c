#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    int price;
    int foodType;      // 1: 和食 2: 洋食 3: 麺類 4: 軽食 5: 甘いもの
    int fullness;      // 1: 軽い 2: 普通 3: がっつり
    int tempType;      // 1: 冷たい 2: 温かい 3: どちらでも
    int moodMatch;     // 1: 疲れた 2: 元気 3: 気分転換 4: ゆっくりしたい
    int vibeType;      // 1: 明るい 2: 落ち着く 3: やさしい接客 4: にぎやか
} FoodSpot;

typedef struct {
    char name[60];
    int moodMatch;     // 1: 疲れた 2: 元気 3: 気分転換 4: ゆっくりしたい
    int timeNeed;      // 必要時間（分）
    int placeType;     // 1: 人気 2: ローカル
    int actionType;    // 1: 休む 2: 歩く 3: 発見する
} StopPlace;

void printMoodMenu() {
    printf("気分を選んでください:\n");
    printf("1. 疲れた\n");
    printf("2. 元気\n");
    printf("3. 気分転換したい\n");
    printf("4. ゆっくりしたい\n");
}

void printFoodTypeMenu() {
    printf("食べたいものを選んでください:\n");
    printf("1. 和食\n");
    printf("2. 洋食\n");
    printf("3. 麺類\n");
    printf("4. 軽食\n");
    printf("5. 甘いもの\n");
}

void printFullnessMenu() {
    printf("空腹度を選んでください:\n");
    printf("1. 軽く食べたい\n");
    printf("2. ふつう\n");
    printf("3. がっつり食べたい\n");
}

void printTempMenu() {
    printf("今日はどんなものがいいですか？\n");
    printf("1. 冷たいもの\n");
    printf("2. 温かいもの\n");
    printf("3. どちらでも\n");
}

void printVibeMenu() {
    printf("どんな雰囲気の場所がいいですか？\n");
    printf("1. 明るい\n");
    printf("2. 落ち着く\n");
    printf("3. やさしい接客\n");
    printf("4. にぎやか\n");
}

void printActionMenu() {
    printf("寄り道では何をしたいですか？\n");
    printf("1. 休みたい\n");
    printf("2. 少し歩きたい\n");
    printf("3. 新しいものを見つけたい\n");
}

void printPlaceTypeMenu() {
    printf("どんな場所を知りたいですか？\n");
    printf("1. 人気な場所\n");
    printf("2. ローカルな場所\n");
    printf("3. どちらでも\n");
}

const char* moodText(int mood) {
    switch (mood) {
        case 1: return "疲れた";
        case 2: return "元気";
        case 3: return "気分転換したい";
        case 4: return "ゆっくりしたい";
        default: return "未選択";
    }
}

int main() {
    srand((unsigned int)time(NULL));

    FoodSpot foods[] = {
        {"きつねうどん", 420, 3, 2, 2, 1, 2},
        {"カレーライス", 500, 2, 3, 2, 2, 4},
        {"おにぎりセット", 320, 1, 1, 3, 4, 3},
        {"サンドイッチ", 350, 4, 1, 3, 3, 1},
        {"ラーメン", 550, 3, 3, 2, 2, 4},
        {"オムライス", 530, 2, 2, 2, 3, 1},
        {"プリン", 200, 5, 1, 3, 4, 3},
        {"アイス", 180, 5, 1, 1, 3, 1},
        {"そば", 430, 3, 2, 1, 3, 2},
        {"定食", 600, 1, 3, 2, 2, 3},
        {"ホットサンド", 380, 4, 2, 2, 1, 3},
        {"お茶漬け", 300, 1, 1, 2, 4, 2}
    };

    StopPlace places[] = {
        {"ベンチでひと休み", 1, 5, 1, 1},
        {"静かな中庭", 4, 10, 2, 1},
        {"少し遠くの売店まで歩く", 2, 10, 1, 2},
        {"地元の小さなパン屋", 3, 15, 2, 3},
        {"人気のカフェ", 3, 20, 1, 3},
        {"川辺を少し歩く", 2, 15, 2, 2},
        {"雑貨コーナーを見る", 3, 10, 1, 3},
        {"穴場の休憩スポット", 1, 10, 2, 1},
        {"人通りの少ない道を歩く", 4, 15, 2, 2},
        {"話題のお店をのぞく", 2, 10, 1, 3}
    };

    int foodCount = sizeof(foods) / sizeof(foods[0]);
    int placeCount = sizeof(places) / sizeof(places[0]);

    int budget, mood, foodType, fullness, tempType, vibeType;
    int walkMood, availableTime, actionType, placeType;

    int foodCandidates[50];
    int placeCandidates[50];
    int foodCandidateCount = 0;
    int placeCandidateCount = 0;

    printf("========================================\n");
    printf("   きぶんよりみち 〜プロトタイプ〜\n");
    printf("========================================\n");

    printf("\n【1】食堂でのおすすめを決めます\n");
    printf("予算を入力してください（円）: ");
    scanf("%d", &budget);

    printMoodMenu();
    printf("番号: ");
    scanf("%d", &mood);

    printFoodTypeMenu();
    printf("番号: ");
    scanf("%d", &foodType);

    printFullnessMenu();
    printf("番号: ");
    scanf("%d", &fullness);

    printTempMenu();
    printf("番号: ");
    scanf("%d", &tempType);

    printVibeMenu();
    printf("番号: ");
    scanf("%d", &vibeType);

    for (int i = 0; i < foodCount; i++) {
        if (foods[i].price <= budget) {
            if (foods[i].foodType == foodType || foodType == 0) {
                if (foods[i].fullness == fullness || foods[i].fullness == 2) {
                    if (foods[i].tempType == tempType || foods[i].tempType == 3 || tempType == 3) {
                        if (foods[i].moodMatch == mood || foods[i].moodMatch == 3) {
                            if (foods[i].vibeType == vibeType) {
                                foodCandidates[foodCandidateCount++] = i;
                            }
                        }
                    }
                }
            }
        }
    }

    if (foodCandidateCount == 0) {
        for (int i = 0; i < foodCount; i++) {
            if (foods[i].price <= budget) {
                foodCandidates[foodCandidateCount++] = i;
            }
        }
    }

    int selectedFood = foodCandidates[rand() % foodCandidateCount];

    printf("\n----------------------------------------\n");
    printf("【食堂おすすめ結果】\n");
    printf("今日のあなたにおすすめのメニューは...\n");
    printf(">>> %s（%d円）\n", foods[selectedFood].name, foods[selectedFood].price);

    printf("この場所の雰囲気のおすすめポイント: ");
    switch (foods[selectedFood].vibeType) {
        case 1:
            printf("明るい雰囲気で元気が出やすいです。\n");
            break;
        case 2:
            printf("落ち着いて食べやすい雰囲気です。\n");
            break;
        case 3:
            printf("やさしい接客が感じられる場所です。\n");
            break;
        case 4:
            printf("にぎやかで活気のある雰囲気です。\n");
            break;
    }

    printf("コメント: ");
    if (mood == 1) {
        printf("今日は疲れているので、気持ちが落ち着く選択がおすすめです。\n");
    } else if (mood == 2) {
        printf("元気があるので、満足感のある選択が合いそうです。\n");
    } else if (mood == 3) {
        printf("いつもと少し違うものを選ぶと気分転換になりそうです。\n");
    } else if (mood == 4) {
        printf("ゆっくり過ごしたい日に合う、やさしい選択です。\n");
    }

    printf("\n【2】寄り道先を決めます\n");
    printMoodMenu();
    printf("番号: ");
    scanf("%d", &walkMood);

    printf("寄り道に使える時間を入力してください（分）: ");
    scanf("%d", &availableTime);

    printActionMenu();
    printf("番号: ");
    scanf("%d", &actionType);

    printPlaceTypeMenu();
    printf("番号: ");
    scanf("%d", &placeType);

    for (int i = 0; i < placeCount; i++) {
        if (places[i].timeNeed <= availableTime) {
            if (places[i].moodMatch == walkMood) {
                if (places[i].actionType == actionType) {
                    if (placeType == 3 || places[i].placeType == placeType) {
                        placeCandidates[placeCandidateCount++] = i;
                    }
                }
            }
        }
    }

    if (placeCandidateCount == 0) {
        for (int i = 0; i < placeCount; i++) {
            if (places[i].timeNeed <= availableTime) {
                placeCandidates[placeCandidateCount++] = i;
            }
        }
    }

    int selectedPlace = placeCandidates[rand() % placeCandidateCount];

    printf("\n----------------------------------------\n");
    printf("【寄り道おすすめ結果】\n");
    printf("今日のあなたにおすすめの寄り道先は...\n");
    printf(">>> %s\n", places[selectedPlace].name);

    printf("紹介タイプ: ");
    if (places[selectedPlace].placeType == 1) {
        printf("人気スポット寄り\n");
    } else {
        printf("ローカル・穴場寄り\n");
    }

    printf("コメント: ");
    if (walkMood == 1) {
        printf("疲れている日は、無理せず休める場所が合っています。\n");
    } else if (walkMood == 2) {
        printf("元気がある日は、少し歩いてみると気分も上がりそうです。\n");
    } else if (walkMood == 3) {
        printf("新しい景色や場所に出会うことで、よい気分転換になります。\n");
    } else if (walkMood == 4) {
        printf("静かで落ち着ける場所に寄ると、心が整いやすいです。\n");
    }

    printf("\n========================================\n");
    printf("今日の気分: %s\n", moodText(mood));
    printf("ご利用ありがとうございました。\n");
    printf("========================================\n");

    return 0;
}