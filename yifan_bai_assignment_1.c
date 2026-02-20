#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAXCANDIDATES 20
#define MAXVOTES      999
#define MAXNAME       21
#define NAMEW         10
#define INF           1000000000

/* 函数原型 */
int  getword(char W[], int limit);
void stage_1(int *m, int *n, char names[][MAXNAME],
             int rank_cand[][MAXCANDIDATES]);
void stage_2(int m, int n, char names[][MAXNAME],
             int rank_cand[][MAXCANDIDATES]);
void stage_3(int m, int n, char names[][MAXNAME],
             int rank_cand[][MAXCANDIDATES]);

int  first_active_choice(int vote[], int m, int active[]);
void tally_round(int m, int n, int rank_cand[][MAXCANDIDATES],
                 int active[], int count[]);

/* ---------------- main ---------------- */
int main(int argc, char *argv[]) {
    (void)argc; (void)argv;

    int cand_m = 0, vote_n = 0;
    char names[MAXCANDIDATES][MAXNAME];
    int rank_cand[MAXVOTES][MAXCANDIDATES];

    stage_1(&cand_m, &vote_n, names, rank_cand);
    stage_2(cand_m, vote_n, names, rank_cand);
    stage_3(cand_m, vote_n, names, rank_cand);

    printf("tadaa!\n");
    return 0;
}

/* ---------------- getword ---------------- */
int getword(char W[], int limit) {
    int c, len = 0;
    while ((c = getchar()) != EOF && !isalpha(c)) { }
    if (c == EOF) return EOF;
    W[len++] = c;
    while (len < limit && (c = getchar()) != EOF && isalpha(c)) {
        W[len++] = c;
    }
    W[len] = '\0';
    return 0;
}

/* ---------------- Stage 1 ---------------- */
void stage_1(int *m, int *n, char names[][MAXNAME],
             int rank_cand[][MAXCANDIDATES]) {
    if (scanf("%d", m) != 1) return;

    for (int i = 0; i < *m; i++) {
        if (getword(names[i], MAXNAME - 1) == EOF) {
            names[i][0] = '\0';
        }
    }

    int tmp[MAXCANDIDATES];
    while (1) {
        int ok = 1;
        for (int j = 0; j < *m; j++) {
            if (scanf("%d", &tmp[j]) != 1) {
                ok = 0;
                break;
            }
        }
        if (!ok) break;
        for (int j = 0; j < *m; j++) {
            rank_cand[*n][j] = tmp[j];
        }
        (*n)++;
    }

    printf("Stage 1\n");
    printf("=======\n\n");
    printf("read %d candidates and %d votes\n", *m, *n);
    printf("voter %d preferences...\n", *n);

    for (int r = 1; r <= *m; r++) {
        for (int c = 0; c < *m; c++) {
            if (rank_cand[*n - 1][c] == r) {
                printf("    rank %2d: %s\n", r, names[c]);
                break;
            }
        }
    }
    printf("\n");
}

/* ---------------- Stage 2 ---------------- */
void stage_2(int m, int n, char names[][MAXNAME],
             int rank_cand[][MAXCANDIDATES]) {
    int active[MAXCANDIDATES];
    int count[MAXCANDIDATES];
    for (int c = 0; c < m; c++) active[c] = 1;

    printf("Stage 2\n");
    printf("=======\n\n");

    for (int round_no = 1;; round_no++) {
        tally_round(m, n, rank_cand, active, count);

        printf("round %d...\n", round_no);
        for (int c = 0; c < m; c++) if (active[c]) {
            double pct = 100.0 * count[c] / (double)n;
            printf("    %-*s: %3d votes, %5.1f%%\n",
                   NAMEW, names[c], count[c], pct);
        }
        printf("    ----\n");

        for (int c = 0; c < m; c++) if (active[c] && count[c] * 2 > n) {
            printf("    %s is declared elected\n\n", names[c]);
            return;
        }

        int elim = -1, minv = INF, remain = 0, last = -1;
        for (int c = 0; c < m; c++) if (active[c]) {
            remain++; last = c;
            if (count[c] < minv) { minv = count[c]; elim = c; }
        }
        if (remain == 1) {
            printf("    %s is declared elected\n\n", names[last]);
            return;
        }

        active[elim] = 0;
        printf("    %s is eliminated and votes distributed\n\n", names[elim]);
    }
}

/* ---------------- Stage 3 ---------------- */
void stage_3(int m, int n, char names[][MAXNAME],
             int rank_cand[][MAXCANDIDATES]) {
    int active[MAXCANDIDATES];
    int count[MAXCANDIDATES];
    for (int c = 0; c < m; c++) active[c] = 1;

    printf("Stage 3\n");
    printf("=======\n\n");

    for (int round_no = 1;; round_no++) {
        tally_round(m, n, rank_cand, active, count);

        /* 排序 idx */
        int idx[MAXCANDIDATES], k = 0;
        for (int c = 0; c < m; c++) if (active[c]) idx[k++] = c;
        for (int i = 1; i < k; i++) {
            int x = idx[i], j = i - 1;
            while (j >= 0) {
                int a = idx[j], better = 0;
                if (count[x] > count[a]) better = 1;
                else if (count[x] == count[a] &&
                         strcmp(names[x], names[a]) < 0) better = 1;
                if (!better) break;
                idx[j+1] = idx[j]; j--;
            }
            idx[j+1] = x;
        }

        printf("round %d...\n", round_no);
        for (int t = 0; t < k; t++) {
            int c = idx[t];
            double pct = 100.0 * count[c] / (double)n;
            printf("    %-*s: %3d votes, %5.1f%%\n",
                   NAMEW, names[c], count[c], pct);
        }
        printf("    ----\n");

        for (int c = 0; c < m; c++) if (active[c] && count[c] * 2 > n) {
            printf("    %s is declared elected\n\n", names[c]);
            return;
        }

        int elim = -1, minv = INF, remain = 0, last = -1;
        for (int c = 0; c < m; c++) if (active[c]) {
            remain++; last = c;
            if (count[c] < minv) { minv = count[c]; elim = c; }
        }
        if (remain == 1) {
            printf("    %s is declared elected\n\n", names[last]);
            return;
        }

        active[elim] = 0;
        printf("    %s is eliminated and votes distributed\n\n", names[elim]);
    }
}

/* ---------------- 共用辅助 ---------------- */
int first_active_choice(int vote[], int m, int active[]) {
    int best_rank = m + 1, chosen = -1;
    for (int c = 0; c < m; c++) {
        if (active[c] && vote[c] < best_rank) {
            best_rank = vote[c];
            chosen = c;
        }
    }
    return chosen;
}

void tally_round(int m, int n, int rank_cand[][MAXCANDIDATES],
                 int active[], int count[]) {
    for (int c = 0; c < m; c++) count[c] = 0;
    for (int v = 0; v < n; v++) {
        int chosen = first_active_choice(rank_cand[v], m, active);
        if (chosen >= 0) count[chosen]++;
    }
}