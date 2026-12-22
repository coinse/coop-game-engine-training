# Week 01 — OS: Memory Management

- **Period:** 2026.12.28 – 2027.01.03
- **Topic:** Process Address Space and Virtual Memory
- **Language:** C or C++

## Learning Objectives

- 프로세스의 주소 공간(Process Address Space)과 Code, Stack, Heap의 역할을 이해한다.
- Virtual Memory를 사용하는 이유와 Virtual Address 및 Physical Address의 차이를 이해한다.
- Paging, Page Table, Page Fault의 기본 동작을 이해한다.
- 코드에서 선언하거나 동적으로 할당한 객체가 프로세스의 주소 공간에서 어떻게 관리되는지 관찰한다.

## Study Materials

주교재: [Operating Systems: Three Easy Pieces (OSTEP)](https://pages.cs.wisc.edu/~remzi/OSTEP/)

### Required Reading

| Chapter | Material | Key Concepts |
| --- | --- | --- |
| 13 | [Address Spaces](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-intro.pdf) | Process Address Space, Virtual Memory, Code, Stack, Heap |
| 14 | [Memory API](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-api.pdf) | Memory Allocation, `malloc()`, `free()` |
| 18 | [Introduction to Paging](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-paging.pdf) | Page, Page Frame, Page Table, Address Translation |
| 21 | [Beyond Physical Memory: Mechanisms](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-beyondphys.pdf) | Page Fault와 Demand Paging의 기본 원리 |

각 챕터는 위의 핵심 개념과 관련된 내용을 중심으로 학습한다. 세부 알고리즘이나 모든 연습 문제를 학습할 필요는 없다.

### Optional Reading

- Chapter 15: [Address Translation](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-mechanism.pdf)
- Chapter 19: [Translation Lookaside Buffers](https://pages.cs.wisc.edu/~remzi/OSTEP/vm-tlbs.pdf)

## Assignment: Integer Sorting and Memory Exploration

C 또는 C++로 정수 배열을 오름차순으로 정렬하는 프로그램을 구현하고, 코드와 데이터가 프로세스 주소 공간에서 어떻게 배치되는지 관찰한다. 정렬 알고리즘은 Insertion Sort를 사용한다.

### Task 1. Observe Memory Addresses and Paging

#### Part A. Process Address Space

다음 입력을 정렬하는 프로그램을 작성한다.

```text
Input:  [7, 3, 9, 1, 5, 3, 8, 2]
Output: [1, 2, 3, 3, 5, 7, 8, 9]
```

프로그램은 아래 요소들을 포함하도록 구성한다.

| Element | Purpose |
| --- | --- |
| Local variable | 함수 내부에 선언한 원본 정수 배열 및 정렬 과정에서 사용하는 지역 변수 (예: key) |
| Dynamically allocated memory | 원본 배열을 복사하고 실제 정렬을 수행할 동적 할당 배열 |
| Function | Insertion Sort를 수행하는 별도 정렬 함수 |

#### Instructions

1. 각 요소가 Code, Stack, Heap 중 어느 메모리 영역에 위치할 것으로 예상하는지 정리한다.
2. 원본 배열을 동적 할당 배열에 복사하고, 정렬 함수를 호출하여 정렬 전후의 배열을 출력한다.
3. 위 표에 나온 각 요소의 주소를 확인한다. 동적 할당 배열의 시작 주소와 이를 가리키는 지역 포인터 변수 자체의 주소를 구분하여 출력한다. 함수 주소는 출력하거나 디버거에서 확인한다.
4. 관찰한 주소를 바탕으로 각 요소의 역할과 메모리 영역을 분석한다. 사용한 동적 메모리는 적절히 해제한다.

운영체제나 컴파일러에 따라 실제 주소와 메모리 배치는 달라질 수 있다. 특정 주소 또는 고정된 주소 순서를 얻을 필요는 없다.

#### Part B. Paging

Part A에서 정렬에 사용한 동적 할당 배열을 활용하여 실제 가상 주소가 페이지 단위로 어떻게 구분되는지 관찰한다.

1. 실행 환경의 기본 Page Size(바이트)를 확인한다. 4 KiB로 고정하여 가정하지 않는다.
2. 정렬에 사용하는 동적 배열의 할당 크기를 Page Size의 두 배 이상으로 확장한다. 실제 정렬은 기존 입력의 8개 원소에 대해서만 수행한다.
3. 배열에 할당된 가상 주소 범위에서 같은 페이지에 속하는 두 주소와 페이지 경계 바로 전후의 주소를 찾는다. 정렬에 사용하지 않는 메모리의 값을 읽을 필요는 없다.
4. 각 Virtual Address를 정수로 표현하고, Page Size를 이용하여 Virtual Page Number(VPN)와 Page Offset을 계산한다.

   ```text
   VPN         = Virtual Address / Page Size  (정수 나눗셈)
   Page Offset = Virtual Address % Page Size
   ```

5. 계산한 결과를 출력하고, 같은 페이지 내에서 주소가 변할 때와 페이지 경계를 넘어갈 때 VPN 및 Offset이 어떻게 달라지는지 설명한다.

다음과 같은 형태로 결과를 정리할 수 있다.

| Address | Virtual Page Number | Page Offset |
| --- | --- | --- |
| Address 1 | | |
| Address 2 | | |
| Address before boundary | | |
| Address after boundary | | |

이 실습에서는 가상 페이지와 주소의 관계를 관찰하며, 실제 Physical Page Number를 찾거나 Page Table을 직접 조회할 필요는 없다.

### Discussion Questions

보고서에는 다음 질문에 대한 답변을 간단히 포함한다.

1. Code, Stack, Heap은 각각 어떤 역할을 하며, Part A에서 관찰한 요소들은 어느 영역에 속하는가? 그 이유는 무엇인가?
2. Local variable에 동적 메모리의 포인터를 저장했을 때 포인터 변수의 주소와 포인터가 가리키는 메모리의 주소는 어떻게 구분되는가?
3. 프로그램에서 관찰한 주소는 Virtual Address인가, Physical Address인가? Virtual Memory는 왜 필요한가?
4. 같은 페이지에 속하는 주소들은 VPN과 Page Offset 중 무엇을 공유하는가? 페이지 경계를 넘으면 무엇이 변하는가?
5. Page Table은 주소 변환에 어떤 역할을 하며, 접근한 페이지가 물리 메모리에 존재하지 않는 경우 어떤 일이 일어날 수 있는가?

## Deliverables

- 실습 소스코드 (예: `src/address_space.cpp`)
- [Weekly Report](../../templates/weekly-report.md)를 활용한 `report.md`
  - 사용한 OS, 컴파일러 및 실행 방법
  - 정렬 전후 출력, 관찰한 주소 및 메모리 영역 분석
  - Page Size, VPN 및 Page Offset 계산 결과와 페이지 경계에 대한 설명
  - 결과 해석 및 Discussion Questions에 대한 답변

복잡한 성능 측정이나 별도의 벤치마크는 요구하지 않는다. Weekly Report의 항목 중 해당하지 않는 부분은 생략해도 된다.

## Submission

최상위 README의 [Submission Guidelines](../../README.md#submission-guidelines)에 따라 `submission/week01` 브랜치에서 실습을 진행하고 Pull Request를 제출한다.