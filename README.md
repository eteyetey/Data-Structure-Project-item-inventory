# Game Inventory Management System

> C++과 자료구조를 활용한 콘솔 기반 게임 인벤토리 관리 시스템

`C++20` · `Data Structure` · `OOP` · `Windows / Linux`

## 1. 프로젝트 소개

본 프로젝트는 게임에서 사용되는 인벤토리 시스템을 C++로 구현한 자료구조 프로젝트입니다.

아이템의 획득, 사용, 삭제, 정렬, 검색, 즐겨찾기뿐만 아니라 별도의 보관함을 생성하고 인벤토리와 보관함 사이에서 아이템을 이동할 수 있습니다.

이중 연결 리스트를 직접 구현하고 STL의 map, vector 등을 함께 활용하여 아이템을 효율적으로 관리하도록 설계하였습니다.

## 2. 주요 기능

| 기능 | 설명 |
|---|---|
| 아이템 추가 | 아이템 ID 및 수량을 입력하여 아이템 획득 |
| 아이템 사용 | 아이템 유형에 따른 수량 및 내구도 처리 |
| 아이템 삭제 | 특정 슬롯의 아이템 전체 또는 일부 삭제 |
| 자동 스택 관리 | 동일한 아이템의 수량 합산 및 슬롯 자동 분할 |
| 아이템 정렬 | ID, 이름, 수량, 획득 시간, 희귀도 기준 정렬 |
| 아이템 검색 | ID, 이름, 카테고리, 희귀도 기반 검색 |
| 즐겨찾기 | 특정 슬롯의 즐겨찾기 등록 및 해제 |
| 보관함 관리 | 보관함 생성, 삭제, 이름 변경 및 용량 설정 |
| 아이템 이동 | 인벤토리와 보관함 사이의 아이템 입고 및 출고 |
| 저장 및 불러오기 | 프로그램 종료 이후에도 아이템 및 보관함 데이터 유지 |
| 입력 검증 | 잘못된 메뉴 번호, 수량 및 입력 형식 처리 |

## 3. 개발 환경

| 항목 | 환경 |
|---|---|
| Language | C++ |
| Standard | ISO C++20 |
| Compiler | GNU g++ |
| Build System | GNU Make |
| Interface | CLI (Command Line Interface) |
| Target OS | Ubuntu 24.04 LTS (64-bit) |
| Additional OS | Windows 10 / 11 |
| Version Control | Git / GitHub |

별도의 외부 C++ 라이브러리를 설치할 필요가 없으며, C++ 표준 라이브러리를 기반으로 동작합니다.

## 4. 프로젝트 다운로드

### 방법 1. GitHub에서 압축파일 다운로드

Git을 사용하지 않고 프로젝트를 다운로드할 수 있습니다.

1. GitHub 레포지토리의 상단에 있는 **Code** 버튼을 클릭합니다.
2. **Download ZIP**을 선택합니다.
3. 다운로드한 압축파일을 원하는 위치에 압축 해제합니다.
4. 압축을 해제한 프로젝트 폴더로 이동합니다.
5. 아래 운영체제별 실행 방법에 따라 컴파일합니다.

별도로 제공된 `.tar.gz` 형식의 프로젝트 압축파일도 사용할 수 있습니다.

Linux에서는 다음 명령어로 압축을 해제합니다.

```bash
mkdir inventory-project
tar -xzf Project_2025403045.tar.gz -C inventory-project
cd inventory-project
```

Windows PowerShell에서는 다음 명령어를 사용합니다.

```powershell
mkdir inventory-project
tar -xzf Project_2025403045.tar.gz -C inventory-project
cd inventory-project
```

### 방법 2. Git Clone

Git이 설치되어 있다면 다음 명령어로 프로젝트를 다운로드할 수 있습니다.

```bash
git clone https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git inventory-project
cd inventory-project
```

### 방법 3. 기존 프로젝트 업데이트

이미 프로젝트를 Clone한 경우에는 프로젝트 디렉터리에서 다음 명령어를 실행하여 최신 코드를 가져올 수 있습니다.

```bash
git pull
```

소스코드가 업데이트된 이후에는 다시 컴파일해야 합니다.

## 5. Linux 실행 방법

Ubuntu 24.04 LTS 환경을 기준으로 설명합니다.

### 5-1. 필수 프로그램 설치

터미널을 열고 다음 명령어를 실행합니다.

```bash
sudo apt update
sudo apt install -y git build-essential
```

`build-essential` 패키지에는 프로젝트 빌드에 필요한 GCC, g++, Make 등이 포함되어 있습니다.

### 5-2. 설치 확인

```bash
git --version
g++ --version
make --version
```

### 5-3. 프로젝트 컴파일

다운로드한 프로젝트 폴더로 이동한 후 다음 명령어를 실행합니다.

```bash
make
```

Makefile에 정의된 설정에 따라 모든 소스코드가 컴파일되며 `inventory` 실행파일이 생성됩니다.

### 5-4. 프로그램 실행

```bash
./inventory
```

### 5-5. 재컴파일

기존에 생성된 실행파일 및 오브젝트 파일을 삭제하고 처음부터 컴파일하려면 다음 명령어를 사용합니다.

```bash
make clean
make
./inventory
```

Ubuntu 가상 머신(VMware, VirtualBox 등)에서도 동일한 방법으로 실행할 수 있습니다.

## 6. Windows 실행 방법

Windows에서는 네이티브 C++ 컴파일러를 이용하거나 WSL을 이용하여 실행할 수 있습니다.

### 방법 A. MSYS2 / MinGW를 이용한 실행

#### 1. 컴파일러 설치

[MSYS2 공식 홈페이지](https://www.msys2.org/)에서 MSYS2를 다운로드하고 설치합니다.

설치 후 **MSYS2 UCRT64** 터미널을 실행합니다.

```bash
pacman -Syu
```

업데이트 과정에서 터미널을 다시 실행하라는 안내가 나오면 터미널을 종료하고 다시 실행합니다.

이후 C++ 컴파일러와 Git을 설치합니다.

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc git
```

설치 여부를 확인합니다.

```bash
g++ --version
git --version
```

#### 2. 프로젝트 폴더 이동

MSYS2 터미널에서 프로젝트가 저장된 폴더로 이동합니다.

```bash
cd "/c/Users/사용자명/Downloads/inventory-project"
```

실제 프로젝트가 저장된 경로에 맞게 변경해야 합니다.

#### 3. 소스코드 컴파일

```bash
g++ -std=c++20 -Wall -Wextra main.cpp Action.cpp Item.cpp ItemLinkedList.cpp Inventory.cpp Storage.cpp StorageManager.cpp FileManager.cpp -o inventory.exe
```

컴파일에 성공하면 `inventory.exe` 파일이 생성됩니다.

#### 4. 프로그램 실행

MSYS2 터미널에서는 다음 명령어로 실행합니다.

```bash
./inventory.exe
```

Windows PowerShell에서 g++ 및 필요한 런타임 라이브러리 경로가 PATH 환경변수에 등록되어 있다면 동일한 컴파일 명령어를 사용할 수 있습니다.

PowerShell에서의 실행 명령어는 다음과 같습니다.

```powershell
.\inventory.exe
```

### 방법 B. WSL을 이용한 실행 (권장)

WSL(Windows Subsystem for Linux)을 이용하면 Windows에서도 Linux와 동일한 방식으로 프로젝트를 빌드할 수 있습니다.

#### 1. WSL 설치

관리자 권한으로 PowerShell을 실행합니다.

```powershell
wsl --install
```

설치가 완료되면 필요한 경우 컴퓨터를 재시작하고 Ubuntu의 초기 사용자 설정을 진행합니다.

이미 WSL이 설치되어 있다면 설치 과정을 생략합니다.

#### 2. 개발 도구 설치

Ubuntu 터미널을 실행하고 다음 명령어를 입력합니다.

```bash
sudo apt update
sudo apt install -y git build-essential
```

#### 3. 프로젝트 다운로드 및 실행

```bash
git clone https://github.com/YOUR_USERNAME/YOUR_REPOSITORY.git inventory-project
cd inventory-project
make
./inventory
```

WSL에서는 Linux용 Makefile을 그대로 사용할 수 있습니다.

자세한 설치 방법은 [Microsoft WSL 공식 문서](https://learn.microsoft.com/ko-kr/windows/wsl/install)를 참고하시기 바랍니다.

## 7. 프로그램 사용 방법

### 메인 메뉴

프로그램을 실행하면 다음과 같은 메인 메뉴가 출력됩니다.

```text
========== ITEM INVENTORY ==========
1. Manage Inventory
2. Manage Storage
3. Item Catalog
4. Save
5. Load
0. Exit
====================================
Select >
```

| 번호 | 기능 |
|---|---|
| 1 | 인벤토리 관리 |
| 2 | 보관함 관리 |
| 3 | 전체 아이템 목록 조회 |
| 4 | 현재 데이터 저장 |
| 5 | 기존 저장 데이터 불러오기 |
| 0 | 프로그램 종료 |

각 기능은 해당하는 번호를 입력하여 선택할 수 있습니다.

### 인벤토리 관리

```text
===== MANAGE INVENTORY =====
1. Add Item
2. Use Item
3. Remove Item
4. Transfer to Storage
5. Sort Items
6. Search Items
7. Toggle Favorite
0. Back
```

인벤토리의 기본 최대 슬롯 수는 100개이며, 중첩 가능한 아이템의 기본 슬롯당 최대 수량은 100개입니다.

중첩 가능한 아이템은 기존 슬롯의 수량을 우선적으로 증가시키며, 최대 수량을 초과하는 경우 새로운 슬롯을 생성합니다.

### 보관함 관리

```text
===== STORAGE MANAGER =====
1. List Storages
2. Create Storage
3. Remove Storage
4. Rename Storage
5. Open Storage
0. Back
```

사용자는 여러 개의 보관함을 생성할 수 있으며 각 보관함의 이름, 최대 슬롯 수, 슬롯당 최대 수량을 지정할 수 있습니다.

보관함과 인벤토리 사이에서 아이템을 이동할 수 있으며, 용량이 부족한 경우 실제 이동 가능한 수량만 처리합니다.

## 8. 아이템 유형

아이템의 사용 방식에 따라 다음 네 가지 유형으로 분류합니다.

| 유형 | 설명 |
|---|---|
| Consumable | 사용 시 수량이 감소하는 소모성 아이템 |
| Durability | 사용 시 내구도가 감소하는 아이템 |
| Permanent | 반복적으로 사용할 수 있는 영구 아이템 |
| Unusable | 직접 사용할 수 없는 아이템 |

아이템의 유형은 enum class ItemType을 이용하여 관리합니다.

## 9. 사용 자료구조

### 이중 연결 리스트 (Doubly Linked List)

인벤토리의 실제 아이템 저장 구조로 직접 구현한 이중 연결 리스트를 사용합니다.

```text
HEAD                              TAIL
  |                                 |
  v                                 v
[Item A] <--> [Item B] <--> [Item C]
```

각 노드는 아이템 객체와 이전 노드, 다음 노드에 대한 포인터를 가지고 있습니다.

- 양방향 탐색 지원
- 노드 단위 아이템 삽입 및 삭제
- 아이템의 순서 관리
- 슬롯 단위 즐겨찾기 상태 관리
- 정렬 결과에 따른 노드 연결 관계 재구성

### Map

아이템 ID에 대응하는 노드들을 효율적으로 관리하기 위해 다음 자료구조를 사용합니다.

```cpp
map<int, vector<ItemNode*>> itemMap;
```

같은 ID를 가진 여러 아이템 슬롯의 노드 포인터를 저장함으로써 아이템 추가 시 기존 슬롯에 접근할 수 있도록 설계하였습니다.

보관함 관리에도 map을 활용합니다.

```cpp
map<int, unique_ptr<Storage>> storages;
```

각 보관함을 고유 ID로 구분하고 관리합니다.

### Vector

vector는 다음과 같은 보조 자료구조로 사용됩니다.

- 전체 아이템 원본 목록 저장
- 동일 ID를 가진 아이템 노드 포인터 관리
- 검색 결과 저장
- 정렬 과정에서 노드 포인터 임시 저장

### 정렬 알고리즘

연결 리스트의 노드 포인터를 vector에 저장하고, C++ STL의 stable_sort를 이용하여 정렬합니다.

정렬 이후에는 노드의 prev 및 next 포인터를 재구성하여 연결 리스트에 정렬 결과를 반영합니다.

## 10. 클래스 구조

```mermaid
classDiagram
    class Action
    class Item
    class ItemNode
    class ItemLinkedList
    class Inventory
    class Storage
    class StorageManager
    class FileManager

    Action *-- Inventory
    Action *-- StorageManager
    Action --> FileManager
    Action --> Item
    Inventory *-- ItemLinkedList
    Inventory --> ItemNode : ID Index
    ItemLinkedList *-- ItemNode
    ItemNode *-- Item
    Storage *-- Inventory
    StorageManager *-- Storage
    FileManager ..> Inventory
    FileManager ..> Item
```

| 클래스 | 역할 |
|---|---|
| Action | 사용자 입력 및 전체 프로그램 실행 흐름 관리 |
| Item | 아이템 속성, 수량, 내구도 및 사용 기능 관리 |
| ItemNode | 연결 리스트의 개별 노드 |
| ItemLinkedList | 이중 연결 리스트 및 노드 관리 |
| Inventory | 아이템 추가, 삭제, 검색, 정렬 등 관리 |
| Storage | 개별 보관함 및 아이템 이동 관리 |
| StorageManager | 여러 보관함의 생성, 삭제 및 저장 관리 |
| FileManager | 아이템 원본 및 인벤토리 파일 입출력 |

Storage 클래스는 Inventory 클래스를 내부적으로 활용하여 인벤토리의 아이템 관리 기능을 재사용합니다.

## 11. 프로젝트 구조

```text
Inventory Project/
├── main.cpp
├── Action.cpp
├── Action.h
├── Item.cpp
├── Item.h
├── ItemLinkedList.cpp
├── ItemLinkedList.h
├── Inventory.cpp
├── Inventory.h
├── Storage.cpp
├── Storage.h
├── StorageManager.cpp
├── StorageManager.h
├── FileManager.cpp
├── FileManager.h
├── items.txt
├── Makefile
└── README.md
```

## 12. 데이터 저장 구조

프로그램 실행 및 저장 과정에서 다음 파일을 사용합니다.

```text
Inventory Project/
├── items.txt
├── inventory.txt
└── storages/
    ├── storage_list.txt
    ├── storage_1.txt
    └── ...
```

| 파일 | 역할 |
|---|---|
| items.txt | 전체 아이템의 원본 정보 |
| inventory.txt | 사용자의 인벤토리 데이터 |
| storage_list.txt | 생성된 보관함 목록 및 관리 정보 |
| storage_ID.txt | 각 보관함 내부의 아이템 데이터 |

items.txt는 프로그램 실행에 필요한 필수 파일입니다.

inventory.txt 및 storages 디렉터리는 사용자가 Save 기능을 실행할 때 자동으로 생성됩니다.

최초 실행 시에는 빈 인벤토리 상태에서 시작하며, 이전에 저장한 데이터는 메인 메뉴의 Load 기능을 통해 불러올 수 있습니다.

## 13. 문제 해결 및 주의사항

### make 명령어를 찾을 수 없는 경우

```bash
sudo apt install build-essential
```

### 아이템 원본 데이터를 불러오지 못하는 경우

```text
Failed to load item catalog: items.txt
```

프로그램의 실행 위치에 items.txt가 존재하는지 확인해야 합니다.

프로그램은 상대경로를 사용하여 파일에 접근하므로 반드시 items.txt가 위치한 프로젝트 디렉터리에서 실행해야 합니다.

### 저장 데이터를 불러올 수 없는 경우

최초 실행 이후 Save를 수행하지 않았다면 저장 데이터가 존재하지 않으므로 Load에 실패할 수 있습니다.

또한 Windows와 Linux의 줄바꿈 형식(CRLF, LF) 차이로 인해 운영체제 간 저장 데이터 이동 시 문제가 발생할 수 있습니다.

운영체제를 변경하는 경우 저장 파일의 줄바꿈 형식을 확인하거나 새로운 저장 데이터를 생성하는 것을 권장합니다.

### Windows에서 대괄호가 포함된 폴더로 이동할 수 없는 경우

PowerShell은 대괄호를 와일드카드로 처리할 수 있습니다.

이 경우 다음과 같이 LiteralPath 옵션을 사용합니다.

```powershell
Set-Location -LiteralPath "프로젝트 폴더 전체 경로"
```

## 14. 향후 개선 방향

- 운영체제 간 저장 데이터 호환성 개선
- 자동 저장 기능 추가
- GUI 기반 인벤토리 인터페이스 구현
- 아이템 조합 및 제작 시스템 추가
- 대규모 아이템 데이터에 대한 검색 성능 개선
- 다양한 게임 환경에 적용할 수 있도록 구조 확장

## 15. 프로젝트 정보

- 소속: 광운대학교 소프트웨어학부
- 과목: 자료구조실습
- 개발자: 안영민
- 개발 언어: C++20
- 개발 연도: 2026

본 프로젝트는 자료구조의 실제 활용과 객체지향적 소프트웨어 설계를 학습하기 위한 목적으로 제작되었습니다.
