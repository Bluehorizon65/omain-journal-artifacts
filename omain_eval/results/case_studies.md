# Case studies (auto-selected, seed 1234)


## Omain passes, Ghidra fails (n=3)

### 0044_O0
**Original**
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void func0(int x, int base, char *out) {
    int index = 0;
    char temp[33];
    while (x > 0) {
        temp[index++] = (x % base) + '0';
        x = x / base;
    }
    int j = 0;
    while(index > 0) {
        out[j++] = temp[--index];
    }
    out[j] = '\0';
}
```
**omain** (pass)
```c
#include <stdio.h>

int func0(int n, int d, char *s) {
    if (n <= 0 || d <= 0) return 0;
    int i = 0;
    while (n > 0) {
        s[i] = '0' + (n % d);
        n /= d;
        i++;
    }
    for (int j = 0; j < i / 2; j++) {
        char temp = s[j];
        s[j] = s[i - j - 1];
        s[i - j - 1] = temp;
    }
    s[i] = '\0';
    return i;
}

```
**ghidra** (crash)
```c

void func0(int param_1,int param_2,long param_3)

{
  long in_FS_OFFSET;
  int local_4c;
  int local_40;
  int local_3c;
  char acStack_38 [40];
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  local_40 = 0;
  for (local_4c = param_1; 0 < local_4c; local_4c = local_4c / param_2) {
    acStack_38[local_40] = (char)(local_4c % param_2) + '0';
    local_40 = local_40 + 1;
  }
  local_3c = 0;
  while (0 < local_40) {
    local_40 = local_40 + -1;
    *(char *)(local_3c + param_3) = acStack_38[local_40];
    local_3c = local_3c + 1;
  }
  *(undefined1 *)(param_3 + local_3c) = 0;
  if (local_10 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return;
}


```
### 0011_O2
**Original**
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *func0(const char *a, const char *b) {
    int len_a = strlen(a);
    int len_b = strlen(b);
    int min_len = len_a < len_b ? len_a : len_b;
    char *output = malloc((min_len + 1) * sizeof(char));
    if (!output) return NULL;

    for (int i = 0; i < min_len; i++) {
        output[i] = (a[i] == b[i]) ? '0' : '1';
    }
    output[min_len] = '\0';
    return output;
}
```
**omain** (pass)
```c
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int64_t func0(char* s1, char* s2) {
    size_t len1 = strlen(s1);
    size_t len2 = strlen(s2);
    size_t max_len = (len1 > len2) ? len1 : len2;
    max_len++;
    
    char* result = malloc(max_len * sizeof(char));
    if (result == NULL) return 0;
    
    for (size_t i = 0; i < max_len - 1; i++) {
        char c1 = s1[i];
        char c2 = s2[i];
        
        if (c1 != c2) {
            result[i] = '1';
        } else {
            result[i] = '0';
        }
    }
    
    result[max_len - 1] = '\0';
    
    return (int64_t)(uintptr_t)result;
}

```
**ghidra** (compile_error)
```c

void func0(char *param_1,char *param_2)

{
  int iVar1;
  size_t sVar2;
  size_t sVar3;
  void *pvVar4;
  long lVar5;
  
  sVar2 = strlen(param_1);
  sVar3 = strlen(param_2);
  iVar1 = (int)sVar2;
  if ((int)sVar3 < (int)sVar2) {
    iVar1 = (int)sVar3;
  }
  pvVar4 = malloc((long)(iVar1 + 1));
  if (pvVar4 != (void *)0x0) {
    lVar5 = 0;
    if (0 < iVar1) {
      do {
        *(char *)((long)pvVar4 + lVar5) = (param_1[lVar5] != param_2[lVar5]) + '0';
        lVar5 = lVar5 + 1;
      } while (iVar1 != lVar5);
    }
    *(undefined1 *)((long)pvVar4 + (long)iVar1) = 0;
  }
  return;
}


```
### 0061_O3
**Original**
```c
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

bool func0(const char *brackets) {
    int level = 0;
    for (int i = 0; i < strlen(brackets); i++) {
        if (brackets[i] == '(') level += 1;
        if (brackets[i] == ')') level -= 1;
        if (level < 0) return false;
    }
    return level == 0;
}
```
**omain** (pass)
```c
#include <stdio.h>
#include <string.h>

int func0(char *str) {
    int len = strlen(str);
    int count = 0;
    for (int i = 0; i < len; i++) {
        if (str[i] == '(') count++;
        else if (str[i] == ')') count--;
        if (count < 0) break;
    }
    return count == 0;
}

```
**ghidra** (compile_error)
```c

undefined8 func0(char *param_1)

{
  size_t sVar1;
  char *pcVar2;
  int iVar3;
  bool bVar4;
  
  sVar1 = strlen(param_1);
  iVar3 = 0;
  pcVar2 = param_1 + sVar1;
  do {
    if (param_1 == pcVar2) {
      return CONCAT71((int7)((ulong)pcVar2 >> 8),iVar3 == 0);
    }
    if (*param_1 == '(') {
      iVar3 = iVar3 + 1;
    }
    else if (*param_1 == ')') {
      bVar4 = iVar3 == 0;
      iVar3 = iVar3 + -1;
      if (bVar4) {
        return 0;
      }
    }
    param_1 = param_1 + 1;
  } while( true );
}


```

## Ghidra passes, Omain fails (n=361)

### 0018_O2
**Original**
```c
#include <stdio.h>
#include <string.h>

int func0(const char *str, const char *substring) {
    int out = 0;
    int str_len = strlen(str);
    int sub_len = strlen(substring);
    if (str_len == 0) return 0;
    for (int i = 0; i <= str_len - sub_len; i++) {
        if (strncmp(&str[i], substring, sub_len) == 0)
            out++;
    }
    return out;
}
```
**omain** (assert_fail)
```c
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int64_t func0(char *str1, char *str2) {
    size_t len1 = strlen(str1);
    if (len1 == 0) return 0;
    size_t len2 = strlen(str2);
    if (len2 > len1) return 0;
    for (size_t i = 0; i < len2; ++i) {
        if (str1[i] != str2[i]) return 0;
    }
    return 1;
}

```
**ghidra** (pass)
```c

ulong func0(char *param_1,char *param_2)

{
  char *pcVar1;
  size_t sVar2;
  size_t sVar3;
  ulong uVar4;
  int iVar5;
  
  sVar2 = strlen(param_1);
  uVar4 = sVar2 & 0xffffffff;
  if ((int)sVar2 != 0) {
    sVar3 = strlen(param_2);
    iVar5 = (int)sVar2 - (int)sVar3;
    if (iVar5 < 0) {
      uVar4 = 0;
    }
    else {
      uVar4 = 0;
      pcVar1 = param_1 + (long)iVar5 + 1;
      do {
        iVar5 = strncmp(param_1,param_2,(long)(int)sVar3);
        uVar4 = (ulong)((int)uVar4 + (uint)(iVar5 == 0));
        param_1 = param_1 + 1;
      } while (param_1 != pcVar1);
    }
  }
  return uVar4;
}


```
### 0136_O2
**Original**
```c
#include <stdio.h>

void func0(const int *lst, int size, int result[2]) {
    int maxneg = 0;
    int minpos = 0;
    for (int i = 0; i < size; i++) {
        if (lst[i] < 0 && (maxneg == 0 || lst[i] > maxneg)) maxneg = lst[i];
        if (lst[i] > 0 && (minpos == 0 || lst[i] < minpos)) minpos = lst[i];
    }
    result[0] = maxneg;
    result[1] = minpos;
}
```
**omain** (compile_error)
```c
#include <stdio.h>

int func0(int *array, int size) {
    if (size <= 0) return 0;
    int min = array[0];
    int max = array[0];
    for (int i = 1; i < size; i++) {
        if (array[i] < min) min = array[i];
        if (array[i] > max) max = array[i];
    }
    array[0] = min;
    array[1] = max;
    return 0;
}

```
**ghidra** (pass)
```c

void func0(int *param_1,int param_2,int *param_3)

{
  int *piVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  bool bVar6;
  
  if (param_2 < 1) {
    *param_3 = 0;
    param_3[1] = 0;
    return;
  }
  iVar3 = 0;
  piVar1 = param_1 + param_2;
  iVar4 = 0;
  do {
    while( true ) {
      iVar2 = *param_1;
      if (-1 < iVar2) break;
      iVar5 = iVar2;
      if (iVar2 <= iVar4) {
        iVar5 = iVar4;
      }
      bVar6 = iVar4 != 0;
      iVar4 = iVar2;
      if (bVar6) {
        iVar4 = iVar5;
      }
      param_1 = param_1 + 1;
      if (param_1 == piVar1) goto LAB_00101594;
    }
    if (iVar2 != 0) {
      iVar5 = iVar2;
      if (iVar3 <= iVar2) {
        iVar5 = iVar3;
      }
      bVar6 = iVar3 != 0;
      iVar3 = iVar2;
      if (bVar6) {
        iVar3 = iVar5;
      }
    }
    param_1 = param_1 + 1;
  } while (param_1 != piVar1);
LAB_00101594:
  *param_3 = iVar4;
  param_3[1] = iVar3;
  return;
}


```
### 0007_O0
**Original**
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **func0(char **strings, int size, const char *substring, int *out_size) {
    char **out = NULL;
    int count = 0;
    for (int i = 0; i < size; i++) {
        if (strstr(strings[i], substring) != NULL) {
            out = (char **)realloc(out, sizeof(char *) * (count + 1));
            out[count] = strings[i];
            count++;
        }
    }
    *out_size = count;
    return out;
}
```
**omain** (crash)
```c
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int64_t func0(char *str, size_t old_len, char **new_str, size_t new_size) {
    char *p;
    size_t count = 0;

    while (1) {
        p = strstr(str + count * 8, "example");
        if (!p) break;
        
        *new_str = realloc(*new_str, new_size);
        memmove(*new_str + count * 8, str + count * 8, 8);
        (*new_str)[count * 8] = p - str;

        count++;
    }

    (*new_str)[count * 8] = old_len;
    return (int64_t)*new_str;
}

```
**ghidra** (pass)
```c

void * func0(long param_1,int param_2,char *param_3,int *param_4)

{
  char *pcVar1;
  int local_18;
  int local_14;
  void *local_10;
  
  local_10 = (void *)0x0;
  local_18 = 0;
  for (local_14 = 0; local_14 < param_2; local_14 = local_14 + 1) {
    pcVar1 = strstr(*(char **)(param_1 + (long)local_14 * 8),param_3);
    if (pcVar1 != (char *)0x0) {
      local_10 = realloc(local_10,(long)(local_18 + 1) * 8);
      *(undefined8 *)((long)local_10 + (long)local_18 * 8) =
           *(undefined8 *)(param_1 + (long)local_14 * 8);
      local_18 = local_18 + 1;
    }
  }
  *param_4 = local_18;
  return local_10;
}


```

## Both fail (n=260)

### 0027_O3
**Original**
```c
#include <stdio.h>
#include <string.h>

void func0(const char* str, char* out) {
    int length = strlen(str);
    for (int i = 0; i < length; i++) {
        char w = str[i];
        if (w >= 'a' && w <= 'z') {
            w -= 32;
        } else if (w >= 'A' && w <= 'Z') {
            w += 32;
        }
        out[i] = w;
    }
    out[length] = '\0';
}
```
**omain** (compile_error)
```c
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int func0(char *str) {
    size_t len = strlen(str);
    if (len <= 6 || len > 14) return 0;
    for (size_t i = 0; i < len; ++i) {
        char ch = str[i];
        if (ch >= 'a' && ch <= 'z') continue;
        if (ch >= 'A' && ch <= 'Z') continue;
        if (ch == '_') continue;
        return 0;
    }
    for (size_t i = 0; i < len - 1; ++i) {
        char a = str[i];
        char b = str[i + 1];
        if ((a >= 'a' && b >= 'a' && abs(a - b) == 1) || 
            (a >= 'A' && b >= 'A' && abs(a - b) == 1)) return 0;
    }
    return 1;
}

```
**ghidra** (compile_error)
```c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void func0(char *param_1,long param_2)

{
  byte *pbVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  byte bVar9;
  char cVar10;
  char cVar11;
  char cVar12;
  char cVar13;
  char cVar14;
  char cVar15;
  char cVar16;
  char cVar17;
  char cVar18;
  char cVar19;
  char cVar20;
  char cVar21;
  char cVar22;
  char cVar23;
  char cVar24;
  char cVar25;
  char cVar26;
  char cVar27;
  char cVar28;
  char cVar29;
  char cVar30;
  char cVar31;
  char cVar32;
  char cVar33;
  char cVar34;
  char cVar35;
  char cVar36;
  char cVar37;
  char cVar38;
  char cVar39;
  char cVar40;
  char cVar41;
  char cVar42;
  char cVar43;
  char cVar44;
  char cVar45;
  char cVar46;
  char cVar47;
  char cVar48;
  char cVar49;
  char cVar50;
  char cVar51;
  char cVar52;
  char cVar53;
  char cVar54;
  char cVar55;
  char cVar56;
  char cVar57;
  char cVar58;
  char cVar59;
  char cVar60;
  char cVar61;
  char cVar62;
  char cVar63;
  char cVar64;
  char cVar65;
  char cVar66;
  char cVar67;
  char cVar68;
  char cVar69;
  char cVar70;
  char cVar71;
  char cVar72;
  uint uVar73;
  int iVar74;
  size_t sVar75;
  ulong uVar76;
  long lVar77;
  uint uVar78;
  int iVar79;
  char cVar80;
  uint uVar81;
  byte bVar82;
  byte bVar86;
  byte bVar87;
  byte bVar88;
  byte bVar89;
  byte bVar90;
  byte bVar91;
  byte bVar92;
  undefined1 auVar83 [16];
  undefined1 au
```
### 0032_O1
**Original**
```c
#include <stdio.h>
#include <math.h>

double func0(const double *xs, int size) {
    double ans = 0.0;
    double value, driv, x_pow;
    int i;

    value = xs[0];
    for (i = 1; i < size; i++) {
        x_pow = 1.0;
        for (int j = 0; j < i; j++) {
            x_pow *= ans;
        }
        value += xs[i] * x_pow;
    }

    while (fabs(value) > 1e-6) {
        driv = 0.0;
        for (i = 1; i < size; i++) {
            x_pow = 1.0;
            for (int j = 1; j < i; j++) {
                x_pow *= ans;
            }
            driv += i * xs[i] * x_pow;
        }
        ans = ans - value / driv;

        value = xs[0];
        for (i = 1; i < size; i++) {
            x_pow = 1.0;
            for (int j = 0; j < i; j++) {
                x_pow *= ans;
            }
            value += xs[i] * x_pow;
        }
    }

    return ans;
}
```
**omain** (compile_error)
```c
#include <stdint.h>
#include <stdio.h>

int64_t func0(int32_t n) {
    if (n > 1) {
        double sum = 0;
        for (int32_t i = 1; i <= n; ++i) {
            sum += (double)i / i * n;
        }
        return (int64_t)(sum + 0.5);
    } else {
        return 1;
    }
}

```
**ghidra** (compile_error)
```c

double func0(double *param_1,uint param_2)

{
  double dVar1;
  int iVar2;
  int iVar3;
  ulong uVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  
  dVar1 = *param_1;
  dVar7 = dVar1;
  if (1 < (int)param_2) {
    uVar4 = 1;
    do {
      while( true ) {
        iVar2 = 0;
        dVar5 = DAT_00102090;
        if (0 < (int)uVar4) break;
        dVar7 = dVar7 + param_1[uVar4];
        uVar4 = uVar4 + 1;
      }
      do {
        dVar5 = dVar5 * 0.0;
        iVar2 = iVar2 + 1;
      } while (iVar2 != (int)uVar4);
      dVar7 = dVar7 + dVar5 * param_1[uVar4];
      uVar4 = uVar4 + 1;
    } while (uVar4 != param_2);
  }
  dVar5 = 0.0;
  if ((double)((ulong)dVar7 & DAT_001020b0) <= DAT_00102098) {
    dVar5 = 0.0;
  }
  else {
    do {
      if ((int)param_2 < 2) {
        dVar5 = dVar5 - dVar7 / 0.0;
        dVar7 = dVar1;
      }
      else {
        uVar4 = 1;
        dVar8 = 0.0;
        do {
          iVar3 = (int)uVar4;
          iVar2 = 1;
          dVar6 = DAT_00102090;
          if (1 < iVar3) {
            do {
              dVar6 = dVar6 * dVar5;
              iVar2 = iVar2 + 1;
            } while (iVar2 != iVar3);
          }
          dVar8 = dVar8 + dVar6 * (double)iVar3 * param_1[uVar4];
          uVar4 = uVar4 + 1;
        } while (param_2 != uVar4);
        dVar5 = dVar5 - dVar7 / dVar8;
        uVar4 = 1;
        dVar7 = dVar1;
        do {
          while( true ) {
            iVar2 = 0;
            dVar8 = DAT_00102090;
            if
```
### 0124_O0
**Original**
```c
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int func0(const char *date) {
    int mm, dd, yy;

    if (strlen(date) != 10) return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (date[i] != '-') return 0;
        } else {
            if (date[i] < '0' || date[i] > '9') return 0;
        }
    }

    char str_month[3] = {date[0], date[1], '\0'};
    char str_day[3] = {date[3], date[4], '\0'};
    char str_year[5] = {date[6], date[7], date[8], date[9], '\0'};

    mm = atoi(str_month);
    dd = atoi(str_day);
    yy = atoi(str_year);

    if (mm < 1 || mm > 12) return 0;
    if (dd < 1 || dd > 31) return 0;
    if ((mm == 4 || mm == 6 || mm == 9 || mm == 11) && dd == 31) return 0;
    if (mm == 2 && dd > 29) return 0;

    return 1;
}
```
**omain** (assert_fail)
```c
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

int func0(char *str) {
    if (strlen(str) != 10) return 0;

    int count = 0;
    for (int i = 0; i < 10; i++) {
        char ch = str[i];
        if ((ch < '0' || ch > '9') && ch != '+' && ch != '-') return 0;
        if (ch == '-' || ch == '+') continue;
        count++;
    }

    if (count != 5) return 0;

    int a1 = atoi(str);
    int a2 = atoi(str + 3);
    int a3 = atoi(str + 6);

    if (a1 <= 0 || a1 > 12) return 0;
    if (a2 <= 0 || a2 > 31) return 0;

    switch (a3) {
        case 4:
        case 6:
        case 9:
        case 11:
            if (a1 == 2 && a2 > 29) return 0;
            break;
        default:
            if (a2 != 31) return 0;
    }

    return a1 * 10000 + a2 * 100 + a3;
}

```
**ghidra** (crash)
```c

undefined8 func0(char *param_1)

{
  int iVar1;
  int iVar2;
  size_t sVar3;
  undefined8 uVar4;
  long in_FS_OFFSET;
  int local_2c;
  char local_1b;
  char local_1a;
  undefined1 local_19;
  char local_18;
  char local_17;
  undefined1 local_16;
  char local_15;
  char local_14;
  char local_13;
  char local_12;
  undefined1 local_11;
  long local_10;
  
  local_10 = *(long *)(in_FS_OFFSET + 0x28);
  sVar3 = strlen(param_1);
  if (sVar3 == 10) {
    for (local_2c = 0; local_2c < 10; local_2c = local_2c + 1) {
      if ((local_2c == 2) || (local_2c == 5)) {
        if (param_1[local_2c] != '-') {
          uVar4 = 0;
          goto LAB_0010135b;
        }
      }
      else if ((param_1[local_2c] < '0') || ('9' < param_1[local_2c])) {
        uVar4 = 0;
        goto LAB_0010135b;
      }
    }
    local_1b = *param_1;
    local_1a = param_1[1];
    local_19 = 0;
    local_18 = param_1[3];
    local_17 = param_1[4];
    local_16 = 0;
    local_15 = param_1[6];
    local_14 = param_1[7];
    local_13 = param_1[8];
    local_12 = param_1[9];
    local_11 = 0;
    iVar1 = atoi(&local_1b);
    iVar2 = atoi(&local_18);
    atoi(&local_15);
    if ((iVar1 < 1) || (0xc < iVar1)) {
      uVar4 = 0;
    }
    else if ((iVar2 < 1) || (0x1f < iVar2)) {
      uVar4 = 0;
    }
    else if (((((iVar1 == 4) || (iVar1 == 6)) || (iVar1 == 9)) || (iVar1 == 0xb)) && (iVar2 == 0x1f)
            ) {
      uVar4 = 0;
    }
    else if ((iVar1 == 2) && (0x1d < iVar2)) {
      uVar4 = 0;
    }
    
```