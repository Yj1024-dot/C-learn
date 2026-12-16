#include <stdio.h>
#include <string.h>

#define N 20
#define MAX_UNDO 32

int main(void) {
    int ditu[N][N] = {0};
    int ant_r = 10, ant_c = 10;
    int ant_dir = 0;
    int steps = 0;
    char arrow[4] = {'^', '>', 'v', '<'};
    char line[128];

    int his_r[MAX_UNDO], his_c[MAX_UNDO];
    int his_color[MAX_UNDO], his_dir[MAX_UNDO];
    int his_count = 0;

    while (1) {
        int black = 0;
        for (int r = 0; r < N; r++) {
            for (int c = 0; c < N; c++) {
                if (ditu[r][c] == 1) black++;
                if (r == ant_r && c == ant_c) {
                    printf(" %c", arrow[ant_dir]);
                } else if (ditu[r][c] == 0) {
                    printf(" .");
                } else {
                    printf(" #");
                }
            }
            printf("\n");
        }

        printf("步数:%d 黑格:%d 白格:%d 蚂蚁(%d,%d)朝 %c 脚下:%s\n",
               steps, black, N * N - black, ant_r, ant_c, arrow[ant_dir],
               ditu[ant_r][ant_c] ? "黑" : "白");
        printf("s=一步  正整数=连续走该步数  u=撤销  ");
        printf("save 文件名  load 文件名  q=退出\n");

        if (fgets(line, sizeof line, stdin) == NULL) break;

        int n = 0;
        char rest[32];
        int num = sscanf(line, " %d %31s", &n, rest);

        if (num == 2) {
            printf("用法: 直接输入一个正整数, 例如 5\n");
            continue;
        }

        if (num == 1) {
            if (n <= 0) {
                printf("步数必须是正整数\n");
                continue;
            }
        } else {
            char cmd[32], extra[64], junk[64];
            int count = sscanf(line, " %31s %63s %63s", cmd, extra, junk);
            if (count < 1) continue;

            if (strcmp(cmd, "q") == 0) {
                if (count != 1) {
                    printf("用法: q\n");
                    continue;
                }
                break;
            } else if (strcmp(cmd, "s") == 0) {
                if (count != 1) {
                    printf("用法: s\n");
                    continue;
                }
                n = 1;
            } else if (strcmp(cmd, "u") == 0) {
                if (count != 1) {
                    printf("用法: u\n");
                    continue;
                }
                if (his_count == 0) {
                    printf("没有可以撤销的步骤\n");
                } else {
                    his_count--;
                    int r = his_r[his_count];
                    int c = his_c[his_count];
                    ditu[r][c] = his_color[his_count];
                    ant_r = r;
                    ant_c = c;
                    ant_dir = his_dir[his_count];
                    steps--;
                    printf("已经撤销一步\n");
                }
                continue;
            } else if (strcmp(cmd, "save") == 0) {
                if (count != 2) {
                    printf("用法: save 文件名\n");
                    continue;
                }
                FILE *fp = fopen(extra, "w");
                if (fp == NULL) {
                    printf("保存失败：无法打开文件 %s\n", extra);
                    continue;
                }
                fprintf(fp, "%d\n", N);
                for (int r = 0; r < N; r++) {
                    for (int c = 0; c < N; c++) {
                        fprintf(fp, "%d", ditu[r][c]);
                        if (c < N - 1) fprintf(fp, " ");
                    }
                    fprintf(fp, "\n");
                }
                fprintf(fp, "%d %d %d\n", ant_r, ant_c, ant_dir);
                fprintf(fp, "%d\n", steps);
                fclose(fp);
                printf("保存成功：%s\n", extra);
                continue;
            } else if (strcmp(cmd, "load") == 0) {
                if (count != 2) {
                    printf("用法: load 文件名\n");
                    continue;
                }
                FILE *fp = fopen(extra, "r");
                if (fp == NULL) {
                    printf("读取失败：无法打开文件 %s\n", extra);
                    continue;
                }

                int size = 0;
                int temp[N][N];
                int tr = 0, tc = 0, td = 0, ts = 0;
                int ok = 1;

                if (fscanf(fp, "%d", &size) != 1 || size != N) ok = 0;
                for (int r = 0; r < N && ok; r++) {
                    for (int c = 0; c < N; c++) {
                        int v;
                        if (fscanf(fp, "%d", &v) != 1 || (v != 0 && v != 1)) {
                            ok = 0;
                            break;
                        }
                        temp[r][c] = v;
                    }
                }
                if (ok && fscanf(fp, "%d %d %d", &tr, &tc, &td) != 3) ok = 0;
                if (ok && (tr < 0 || tr >= N || tc < 0 || tc >= N ||
                           td < 0 || td >= 4)) ok = 0;
                if (ok && (fscanf(fp, "%d", &ts) != 1 || ts < 0)) ok = 0;
                if (ok) {
                    char junk2[2];
                    if (fscanf(fp, "%1s", junk2) == 1) ok = 0;
                }
                fclose(fp);

                if (!ok) {
                    printf("读取失败：文件内容不符合要求，当前状态未改变\n");
                    continue;
                }

                for (int r = 0; r < N; r++)
                    for (int c = 0; c < N; c++)
                        ditu[r][c] = temp[r][c];
                ant_r = tr;
                ant_c = tc;
                ant_dir = td;
                steps = ts;
                his_count = 0;
                printf("读取成功：%s\n", extra);
                continue;
            } else if (strcmp(cmd, "run") == 0) {
                if (sscanf(line, " %*s %d %63s", &n, junk) != 1 || n <= 0) {
                    printf("用法: run N, 或直接输入 N\n");
                    continue;
                }
            } else {
                printf("未知命令\n");
                continue;
            }
        }

        int done = 0;
        for (int i = 0; i < n; i++) {
            int new_dir;
            if (ditu[ant_r][ant_c] == 0) {
                new_dir = (ant_dir + 1) % 4;
            } else {
                new_dir = (ant_dir + 3) % 4;
            }

            int nr = ant_r, nc = ant_c;
            if (new_dir == 0) nr--;
            else if (new_dir == 1) nc++;
            else if (new_dir == 2) nr++;
            else nc--;

            if (nr < 0 || nr >= N || nc < 0 || nc >= N) {
                break;
            }

            if (his_count == MAX_UNDO) {
                for (int j = 1; j < MAX_UNDO; j++) {
                    his_r[j - 1] = his_r[j];
                    his_c[j - 1] = his_c[j];
                    his_color[j - 1] = his_color[j];
                    his_dir[j - 1] = his_dir[j];
                }
                his_count--;
            }
            his_r[his_count] = ant_r;
            his_c[his_count] = ant_c;
            his_color[his_count] = ditu[ant_r][ant_c];
            his_dir[his_count] = ant_dir;
            his_count++;

            ditu[ant_r][ant_c] = 1 - ditu[ant_r][ant_c];
            ant_dir = new_dir;
            ant_r = nr;
            ant_c = nc;
            steps++;
            done++;
        }

        if (done < n) {
            printf("下一步会走出网格，实际只执行了 %d 步。\n", done);
        }
    }

    return 0;
}