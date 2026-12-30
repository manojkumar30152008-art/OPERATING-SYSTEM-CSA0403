#include <stdio.h>
int main() {
	int nf, n, ref[30], fr[10], i, j, k, faults = 0, hit;
	int cnt[10], loaded[10];
	printf("Enter number of frames: ");
	scanf("%d", &nf);
	printf("Enter length of reference string: ");
	scanf("%d", &n);
	printf("Enter reference string: ");
	for (i = 0; i < n; i++) scanf("%d", &ref[i]);
	for (j = 0; j < nf; j++) {
		fr[j] = -1;
		cnt[j] = 0;
	}
	printf("\nRef\tFrames\t\tStatus\n");
	for (i = 0; i < n; i++) {
		hit = 0;
		for (j = 0; j < nf; j++)             if (fr[j] == ref[i]) {
				hit = 1;
				cnt[j]++;
			}
		if (!hit) {
			int v = 0;
			for (j = 0; j < nf; j++) {
				if (fr[j] == -1) {
					v = j;
					break;
				}
				if (cnt[j] < cnt[v] || (cnt[j] == cnt[v] && loaded[j] < loaded[v])) v = j;
			}
			fr[v] = ref[i];
			cnt[v] = 1;
			loaded[v] = i;
			faults++;
		}
		printf("%d\t", ref[i]);
		for (k = 0; k < nf; k++) fr[k] == -1 ? printf("- ") : printf("%d ", fr[k]);
		printf("\t\t%s\n", hit ? "Hit" : "Fault");
	}
	printf("\nTotal page faults (LFU) = %d\n", faults);
	return 0;
}