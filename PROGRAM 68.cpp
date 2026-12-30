#include <stdio.h>
int main() {
	int nf, n, ref[30], fr[10], i, j, k, faults = 0, hit;
	int last[10], t;
	printf("Enter number of frames: ");
	scanf("%d", &nf);
	printf("Enter length of reference string: ");
	scanf("%d", &n);
	printf("Enter reference string: ");
	for (i = 0; i < n; i++) scanf("%d", &ref[i]);
	for (j = 0; j < nf; j++) {
		fr[j] = -1;
		last[j] = -1;
	}
	printf("\nRef\tFrames\t\tStatus\n");
	for (t = 0; t < n; t++) {
		hit = 0;
		for (j = 0; j < nf; j++)             if (fr[j] == ref[t]) {
				hit = 1;
				last[j] = t;
			}
		if (!hit) {
			int lru = 0;
			for (j = 0; j < nf; j++) {
				if (fr[j] == -1) {
					lru = j;
					break;
				}
				if (last[j] < last[lru]) lru = j;
			}
			fr[lru] = ref[t];
			last[lru] = t;
			faults++;
		}
		printf("%d\t", ref[t]);
		for (k = 0; k < nf; k++) fr[k] == -1 ? printf("- ") : printf("%d ", fr[k]);
		printf("\t\t%s\n", hit ? "Hit" : "Fault");
	}
	printf("\nTotal page faults (LRU) = %d\n", faults);
	return 0;
}