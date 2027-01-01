# Week 01 Report

- **Topic:** OS Memory Management
- **Period:** 2026.12.30 ~ 2026.12.31

<!-- 해당 주차의 Deliverables를 참고하여 간결하게 작성한다. 실습에 해당하지 않는 항목은 생략해도 된다. -->

## 1. Key Concepts

<!-- 이번 주에 학습한 핵심 개념을 자신의 말로 간단히 정리한다. -->

- 프로세스 주소 공간의 구성과 그 일부인 코드, 스택, 힙 구역에 대한 개념을 학습함.
- 지역 변수, 동적 할당 배열, 함수의 시작 주소가 각각 어떤 메모리 구역에 속하는지 실험적으로 확인함.
- Virtual Address의 개념과 그에 따른 Paging에 대한 개념을 학습함.
- 페이지 경계에서 Virtual Address가 어떻게 변하는지 확인함.

**References**

- N/A

## 2. Implementation

<!-- 구현하거나 수정한 내용, 해당 구현 방법을 선택한 이유를 정리한다. -->

- **Implementation:**
  - `main`에서 `malloc`으로 페이지 크기의 두 배만큼 `copy`를 할당함. 원본 배열 `original`의 정수 8개를 `copy`에 복사하고 이 8개만 `insertion_sort`로 정렬함.
  - 같은 배열의 할당 범위에서 한 페이지에 속하는 두 주소와 페이지 경계 직전·직후의 주소를 골라 `print_addr`로 가상 주소, VPN, Page Offset을 출력함. 관찰을 마친 뒤 `free(copy)`로 메모리를 해제함.
- **Design rationale:**
  - C++로 작성하였으나, 메모리 할당 및 해제와 포인터를 명확히 드러내기 위해 C 스타일로 작성함
  - 비슷한 이유로 new/delete가 아닌 malloc/free를 사용함.
  - 어셈블리가 간단해지도록 하기 위해 `cout`이나 `std::print`가 아닌 `printf`를 사용함.

## 3. Experiment

<!-- 실험 또는 측정이 필요한 과제에서 작성한다. -->

- **Hypothesis:**
  - 지역 변수들은 스택, 동적 할당 배열은 힙에 위치하며, `insertion_sort`의 시작 주소는 코드 영역에 속할 것이다.
  - 한 페이지 안에서 VPN은 변하지 않고, Page Offset만 변할 것이다.
  - 페이지 경계에서 VPN은 1 증가하고 Page Offset은 0으로 돌아갈 것이다.
- **Environment:** Arch Linux (Linux 7.3.9-arch1-1, x86_64), Intel Core Ultra 7 258V, g++ 16.2.1, C++23
- **Procedure:** `make run`으로 프로그램을 빌드하고 실행함. 프로그램이 `getchar()`에서 대기하는 동안 출력된 PID를 사용해 `cat /proc/<PID>/maps`로 메모리 매핑을 확인함.

## 4. Results and Analysis

### Part A

정렬 전 `copy`의 값은 원본 배열의 초기값과 같았고, 정렬 후에는 README의 예상 출력과 일치하였음.

프로그램의 출력:
```text
Before: 7 3 9 1 5 3 8 2
Key: 0x7ffdce23b964
After: 1 2 3 3 5 7 8 9
Original: 0x7ffdce23b970
Pointer (&copy): 0x7ffdce23b968
Copied (copy): 0x5651e3482020
Function: 0x5651be81d520
Page size: 4096 bytes
Allocation size (copy): 8192 bytes
addr_1	VA: 0x5651e3483001, VPN: 0x5651e3483, PO: 0x1
addr_2	VA: 0x5651e3483002, VPN: 0x5651e3483, PO: 0x2
before	VA: 0x5651e3482fff, VPN: 0x5651e3482, PO: 0xfff
after	VA: 0x5651e3483000, VPN: 0x5651e3483, PO: 0x0
PID: 3292566
Run cat /proc/3292566/maps in another terminal, then press Enter.
```

프로그램이 출력한 각 주소를 아래 `cat /proc/2639174/maps` 결과의 주소 범위와 비교하여 메모리 영역을 판별함.

```text
5641aa0b7000-5641aa0b8000 r--p 00000000 00:1f 21861710                   /home/yuchan/Git/coop-game-engine-training/weeks/week01-os-memory/build/main
5641aa0b8000-5641aa0b9000 r-xp 00001000 00:1f 21861710                   /home/yuchan/Git/coop-game-engine-training/weeks/week01-os-memory/build/main
5641aa0b9000-5641aa0ba000 r--p 00002000 00:1f 21861710                   /home/yuchan/Git/coop-game-engine-training/weeks/week01-os-memory/build/main
5641aa0ba000-5641aa0bb000 r--p 00002000 00:1f 21861710                   /home/yuchan/Git/coop-game-engine-training/weeks/week01-os-memory/build/main
5641aa0bb000-5641aa0bc000 rw-p 00003000 00:1f 21861710                   /home/yuchan/Git/coop-game-engine-training/weeks/week01-os-memory/build/main
5641c6ddc000-5641c6e0f000 rw-p 00000000 00:00 0                          [heap]
7f4c6fe00000-7f4c6fe24000 r--p 00000000 00:1f 11918113                   /usr/lib/libc.so.6
7f4c6fe24000-7f4c6ff9f000 r-xp 00024000 00:1f 11918113                   /usr/lib/libc.so.6
7f4c6ff9f000-7f4c70015000 r--p 0019f000 00:1f 11918113                   /usr/lib/libc.so.6
7f4c70015000-7f4c70019000 r--p 00214000 00:1f 11918113                   /usr/lib/libc.so.6
7f4c70019000-7f4c7001b000 rw-p 00218000 00:1f 11918113                   /usr/lib/libc.so.6
7f4c7001b000-7f4c70023000 rw-p 00000000 00:00 0 
7f4c701d3000-7f4c701d7000 r--p 00000000 00:1f 10010895                   /usr/lib/libgcc_s.so.1
7f4c701d7000-7f4c701fa000 r-xp 00004000 00:1f 10010895                   /usr/lib/libgcc_s.so.1
7f4c701fa000-7f4c701fe000 r--p 00027000 00:1f 10010895                   /usr/lib/libgcc_s.so.1
7f4c701fe000-7f4c701ff000 r--p 0002b000 00:1f 10010895                   /usr/lib/libgcc_s.so.1
7f4c701ff000-7f4c70200000 rw-p 0002c000 00:1f 10010895                   /usr/lib/libgcc_s.so.1
7f4c70200000-7f4c7029a000 r--p 00000000 00:1f 10010903                   /usr/lib/libstdc++.so.6.0.36
7f4c7029a000-7f4c7041d000 r-xp 0009a000 00:1f 10010903                   /usr/lib/libstdc++.so.6.0.36
7f4c7041d000-7f4c704bd000 r--p 0021d000 00:1f 10010903                   /usr/lib/libstdc++.so.6.0.36
7f4c704bd000-7f4c704ce000 r--p 002bc000 00:1f 10010903                   /usr/lib/libstdc++.so.6.0.36
7f4c704ce000-7f4c704cf000 rw-p 002cd000 00:1f 10010903                   /usr/lib/libstdc++.so.6.0.36
7f4c704cf000-7f4c704d3000 rw-p 00000000 00:00 0 
7f4c704f8000-7f4c704fd000 rw-p 00000000 00:00 0 
7f4c704fd000-7f4c7050d000 r--p 00000000 00:1f 11918123                   /usr/lib/libm.so.6
7f4c7050d000-7f4c705a9000 r-xp 00010000 00:1f 11918123                   /usr/lib/libm.so.6
7f4c705a9000-7f4c70632000 r--p 000ac000 00:1f 11918123                   /usr/lib/libm.so.6
7f4c70632000-7f4c70633000 r--p 00134000 00:1f 11918123                   /usr/lib/libm.so.6
7f4c70633000-7f4c70634000 rw-p 00135000 00:1f 11918123                   /usr/lib/libm.so.6
7f4c70634000-7f4c70636000 rw-p 00000000 00:00 0 
7f4c70636000-7f4c70688000 r--p 00000000 00:1f 12295771                   /etc/ld.so.cache
7f4c70688000-7f4c7068c000 r--p 00000000 00:00 0                          [vvar]
7f4c7068c000-7f4c7068e000 r--p 00000000 00:00 0                          [vvar_vclock]
7f4c7068e000-7f4c70690000 r-xp 00000000 00:00 0                          [vdso]
7f4c70690000-7f4c70691000 r--p 00000000 00:1f 11918104                   /usr/lib/ld-linux-x86-64.so.2
7f4c70691000-7f4c706be000 r-xp 00001000 00:1f 11918104                   /usr/lib/ld-linux-x86-64.so.2
7f4c706be000-7f4c706cd000 r--p 0002e000 00:1f 11918104                   /usr/lib/ld-linux-x86-64.so.2
7f4c706cd000-7f4c706cf000 r--p 0003d000 00:1f 11918104                   /usr/lib/ld-linux-x86-64.so.2
7f4c706cf000-7f4c706d0000 rw-p 0003f000 00:1f 11918104                   /usr/lib/ld-linux-x86-64.so.2
7f4c706d0000-7f4c706d1000 rw-p 00000000 00:00 0 
7ffd9eaf6000-7ffd9eb18000 rw-p 00000000 00:00 0                          [stack]
ffffffffff600000-ffffffffff601000 --xp 00000000 00:00 0                  [vsyscall]
```

| 관찰 대상 | 가상 주소 | 메모리 영역 | 역할 |
| --- | --- | --- | --- |
| `original` | `0x7ffd9eb159a0` | Stack | `main`의 원본 배열 시작 위치 |
| `&key` | `0x7ffd9eb15994` | Stack | 삽입할 값을 저장하는 지역 변수 |
| `&copy` | `0x7ffd9eb15998` | Stack | 포인터 변수 자체의 위치 |
| `copy` | `0x5641c6dee020` | Heap | 정렬할 동적 배열의 시작 위치 |
| `&insertion_sort` | `0x5641aa0b8520` | Code | 정렬 함수의 시작 위치 |

### Part B

`getpagesize()`의 반환값과 `getconf PAGESIZE`의 결과는 모두 4,096바이트였음. Part A에서 정렬에 사용한 `copy`의 시작 주소는 `0x5641c6dee020`이고 할당 크기는 8,192바이트였음. 이 범위에서 선택한 가상 주소를 페이지 크기로 나눈 몫이 VPN이고 나머지가 Page Offset임.

| 관찰 대상 | 가상 주소 | VPN (16진수) | Page Offset (바이트) |
| --- | --- | --- | ---: |
| `addr_1` | `0x5641c6def001` | `0x5641c6def` | 1 |
| `addr_2` | `0x5641c6def002` | `0x5641c6def` | 2 |
| `before_boundary` | `0x5641c6deefff` | `0x5641c6dee` | 4095 |
| `after_boundary` | `0x5641c6def000` | `0x5641c6def` | 0 |

두 경우 모두 주소 차이는 1바이트임. `addr_1`에서 `addr_2`로 이동할 때는 VPN이 같고 Offset만 1 증가했음. 경계 직전에서 직후로 이동할 때는 VPN이 1 증가하고 Offset이 4095에서 0으로 바뀌었음.

**실험의 한계**

- 주소 공간 배치 무작위화(ASLR), 컴파일 옵션, 관찰 코드 추가 여부에 따라 실제 주소는 달라질 수 있음.

## 5. Discussion Questions

<!-- 해당 주차 README에 제시된 Discussion Questions에 번호별로 답변한다. -->

1. Code는 프로그램의 바이너리를 포함함. Stack은 지역 변수를 포함함. Heap은 동적으로 할당된 메모리를 포함함. Part A에서 원 배열과 삽입정렬 키는 지역 변수이므로 Stack, 함수는 프로그램 바이너리의 일부이므로 Code, 동적으로 할당한 배열은 동적으로 할당된 메모리이므로 Heap에 포함되었음.
2. Local variable에 동적 메모리의 포인터를 저장하면 포인터 변수 자체의 위치는 Stack이지만 포인터는 Heap에 있는 메모리를 가리킨다.
3. 관찰한 주소는 가상 주소이다. 가상 메모리는 각 프로세스에 독립된 주소 공간을 제공해 다른 프로세스의 메모리를 보호한다. 연속된 가상 페이지를 서로 떨어진 물리 프레임에 매핑할 수 있기 때문에 물리 메모리를 연속으로 확보할 필요도 없어진다는 장점이 있다.
4. 같은 페이지에 속한 주소는 VPN을 공유하며 Page Offset으로 구분된다. 다음 페이지로 1바이트 넘어가면 VPN은 1 증가하고 Offset은 0이 된다.
5. 페이지 테이블은 VPN을 물리 페이지 번호(PPN)에 매핑한다. 물리 주소는 `PPN × Page Size + Page Offset`이다. 유효한 페이지가 물리 메모리에 없으면 Page fault가 발생한다. 커널은 필요에 따라 새 프레임을 0으로 채우거나 디스크에서 데이터를 읽어 온 뒤 페이지 테이블을 갱신하고 해당 명령을 다시 실행한다. 만약 Page에 대한 접근이 유효하지 않으면 커널은 프로세스에 SIGSEGV를 전달한다.
