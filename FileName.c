#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>	//go!
#include <string.h>//123
#include <stdlib.h>

typedef struct {
	int denomination;
	int sheets_num;
}Money;

void deposit(void);
void withdra(void);

//グローバル変数
int total = 0;
int count;
Money money[10];

int main(void) {
	FILE* fp;
	int i,j,k;
	
	char selection[10];

	printf("************貯金箱　シュミレーション　ソフトウェア************\n");
	while (1) {
		
		fopen_s(&fp, "bank.csv", "r");
		if (fp == NULL) {
			perror("ファイルを開けませんでした\n");
			return;
		}

		total = 0;
		count = 0;
		if (fp != NULL) {
			//ファイルの中身を構造体に格納
			while (fscanf_s(fp, "%d,%d", &money[count].denomination, &money[count].sheets_num) == 2) {
				total += money[count].denomination * money[count].sheets_num;
				count++;
			}
		}
		fclose(fp);
		
		printf("現在の貯金額は、%d円です。", total);
		printf("\n");
		printf("\n");
		printf("1.入金指示  2.出金指示  選択してください。\n");
		printf(">");
		fgets(selection, sizeof(selection), stdin);

		if (strcmp(selection, "1\n") == 0) {
			deposit();
		}
		else if (strcmp(selection, "2\n") == 0) {
			withdra();
		}
		//引数に文字列入力して二つの文字列が等しかったら0を出力
		else if(strcmp(selection, "@C\n") == 0){
			printf("終了します。");
			
		}
		else {
			printf("エラーが出ました。");
		}
	}
	return 0;
}

void deposit(void) {
	FILE* fp;
	char siji[100];
	int coin;
	int num;
	char line[100];
	int i = 0;
	
	
	printf("貯金する金種、枚数を指定してください。例：100,3\n");
	printf(">");
	//fgetsは改行を受け取らないからfgetsで受け取ってから分解する
	fgets(siji, sizeof(siji),stdin);
	sscanf_s(siji,"%d%*[,]%d", &coin, &num);
	printf("%d円を%d枚貯金します。", coin, num);
	
	
	//fp = fopen("bank.csv", "r");
	fopen_s(&fp, "bank.csv", "r");
	if (fp == NULL) {
		perror("ファイルを開けませんでした\n");
		return;
	}

	count = 0;
	if (fp != NULL) {
		//ファイルの中身を構造体に格納
		while (fscanf_s(fp, "%d,%d", &money[count].denomination, &money[count].sheets_num) == 2) {
			//printf("---%d,%d\n", money[j].denomination, money[j].sheets_num);
			//金種同じだったらcount++しない
			if (money[count].denomination != coin) {
				count++;
			}
		}
		printf("^^^%d\n", count);
	}

	//printf("aaa%d\n", coin * num);
	
	fclose(fp);
	
	
	//同じ金種があれば加算
	int found = 0;
	
	for (int j = 0; j < 10; j++) {
		if (money[j].denomination == coin) {
			money[j].sheets_num += num;
			found = 1;

			printf("---%d,%d\n", money[j].denomination, money[j].sheets_num);
			break;
		}
		
	}

	//新しい金種
	if (found == 0) {
		money[count].denomination = coin;
		money[count].sheets_num = num;
		printf("---%d,%d\n", money[count].denomination, money[count].sheets_num);
		
	}


	//構造体の中身をファイルに書き込み
	//上書き保存
	//wは中身全消しaは追記a追加
	fp = fopen("bank.csv", "w");
	if (fp == NULL) {
		perror("ファイルを開けませんでした");
		return;
	}
	
	// 構造体のデータをファイルに格納
	for (int j = 0; j <= count; j++) {
		fprintf(fp, "%d,%d\n",money[j].denomination,money[j].sheets_num);
	}

	fclose(fp);

	


	//// 書式を指定して書き込み
	//fprintf(fp, "%d", denomination);
	//fprintf(fp, "%d\n", sheets_num);

	
}

void withdra(void) {
	FILE* fp;
	// ファイルの中身を削除を実行
	//fp = fopen("bank.csv", "w");
	fopen_s(&fp,"bank.csv", "w");
	
	if (fp == NULL) {
		perror("ファイルを開けませんでした");
		return;
	}
	// すぐ閉じる（空ファイルとして保存される）
	fclose(fp);

	printf("ファイルの中身を削除しました。");
	return 0;
}
