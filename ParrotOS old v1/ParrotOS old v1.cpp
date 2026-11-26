#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>
int charsplit(const char* str, char delimiter, char** arr) {
	if (str == NULL) {
		return -1;
	}
	int count = 0;
	int charnum = 0;
	while (str)
	{
		if (str == delimiter) {
			count++;
			charnum = 0;
		}
		else {
			arr[count][charnum] = str;
		}
	}
	if (count) {
		arr[count] = str;
	}
	return count;
}

void desplit(const char** arr, char delimiter, char* strout) {
	if (arr == NULL) {
		return;
	}
	for (int i = 0; arr[i]; i++) {
		for (int y = 0; arr[i][y]; y++) {
			sprintf(strout, "%s%c", arr[i][y], delimiter);
		}
	}
}

int cutarr(const void* arr, void* out, int start, int end) {
	if (arr == NULL) {
		return -1;
	}
	int i = 0;
	for (i = start; i < end; i++) ((char*)out)[i - start] = ((char*)arr)[i];
	return i - start;
}
char* shellrun(char* command) {
	char** commandarr;
	uint8_t argumentcount = charsplit(command, ' ', commandarr);
	if (strcmp(commandarr[0], "sudo") == 0) {
		char** arr;
		arr = malloc(argumentcount);
		if (!arr) return "Fall Mem not allocated";
		cutarr(commandarr, arr, 1, argumentcount);
		char* out;
		desplit(arr, ' ', out);
		free(arr);
		return shellrun(out);
	}
	else if (strcmp(commandarr[0], "run") == 0) {
		char* d;
		sprintf(d, "%s", system(commandarr[1]));
		return d;
	}
}

int main() {
	char* str = "hello";
	str = 'H'; // 💥 Программа аварийно упадёт (Segmentation Fault)!
	printf("%s\n", str);
	return 0;
}