# mvcSkeleton — CLAUDE.md

## Project Overview

C++20 Win32 콘솔 애플리케이션으로 MVC(Model-View-Controller) 아키텍처 패턴을 실증하는 PoC 프로젝트.
View는 콘솔(stdout/stdin) 기반으로 구현하며, 세 레이어 간 역할 분리와 의존성 방향을 명확히 하는 것이 목표.

- **IDE:** Visual Studio 2022 (MSVC v145, `.slnx` solution format)
- **Language:** C++20 (`/std:c++20`, conformance mode ON)
- **Platform:** Win32 Console (x86/x64, Debug/Release)

---

## Architecture

### 디렉터리 구조 (목표)

```
mvcSkeleton/
├── Model/
│   ├── Model.h / Model.cpp          # 데이터 및 비즈니스 로직
├── View/
│   ├── View.h / View.cpp            # 콘솔 입출력 (표시 전용)
├── Controller/
│   ├── Controller.h / Controller.cpp # 입력 처리 및 Model-View 조율
└── main.cpp                          # 진입점 — Controller 생성 및 루프 실행
```

### 레이어별 책임

| 레이어 | 책임 | 금지 사항 |
|---|---|---|
| **Model** | 데이터 구조 정의, 상태 관리, 비즈니스 로직 | UI/콘솔 코드, Controller 직접 호출 |
| **View** | 콘솔 출력(표시), 사용자 입력 수집 | 비즈니스 로직, Model 직접 수정 |
| **Controller** | 사용자 입력 해석, Model 조작, View 호출 | 비즈니스 로직을 Controller에 직접 구현 |

### 의존성 방향

```
main.cpp → Controller → Model
                      → View
```

- Model은 View와 Controller를 알지 못함
- View는 Model을 알지 못함 (표시할 데이터를 Controller로부터 인자로 전달받음)
- Controller만이 Model과 View 양쪽을 참조함

---

## Coding Conventions

- 클래스명: `PascalCase` (예: `UserModel`, `ConsoleView`, `AppController`)
- 멤버 변수: `m_` 접두사 (예: `m_name`, `m_items`)
- 헤더 가드: `#pragma once`
- 스마트 포인터 우선 (`std::unique_ptr`, `std::shared_ptr`) — raw `new/delete` 지양
- `std::string` 사용 (문자열 리터럴은 `const std::string&` 또는 `std::string_view`)
- 예외 대신 반환값 기반 에러 처리 (`bool` 또는 `std::optional`)

---

## Build

Visual Studio 2022에서 솔루션 열기:

```
mvcSkeleton.slnx
```

또는 MSBuild CLI:

```powershell
msbuild mvcSkeleton\mvcSkeleton.vcxproj /p:Configuration=Debug /p:Platform=x64
```

출력 바이너리: `x64\Debug\mvcSkeleton.exe` (또는 `Win32\Debug\`)

---

## PoC Scope

이 프로젝트는 **패턴 실증**이 목적이므로 아래를 지킨다:

- 기능은 최소 단위로 유지 (예: 간단한 할 일 목록 또는 사용자 정보 CRUD)
- 외부 라이브러리 없음 — 표준 라이브러리(`<iostream>`, `<vector>`, `<string>` 등)만 사용
- 추상화는 MVC 역할 분리에 필요한 수준까지만 도입

---

## Notes for Claude

- 소스 파일 추가 시 반드시 `.vcxproj`의 `<ItemGroup>` 에 `<ClCompile>` / `<ClInclude>` 항목도 함께 추가할 것
- View는 콘솔 전용이므로 `std::cout` / `std::cin` 사용; 플랫폼 API(`WriteConsole` 등) 불필요
- Controller에 비즈니스 로직이 새어 들어가지 않도록 주의 — 로직은 Model 메서드로 위임
- 새 파일 생성 전 기존 레이어 파일을 먼저 확인하여 중복 클래스를 만들지 않을 것
