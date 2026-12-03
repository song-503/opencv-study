# OpenCV Study (C++)

Visual Studio + OpenCV(C++)로 영상처리 실습 기록

## 진도표

| # | 주제 | 상태 |
|---|---|---|
| 00 | [개발환경 구축](00-setup/) | ✅ |
| 01 | [Main 코드](01-main/) | ✅ |
| 02 | [네거티브 이미지](02-negative/) | ✅ |
| 03 | [모자이크 이미지](03-mosaic/) | ✅ |

> ⬜ 시작 전 · 🔄 진행 중 · ✅ 완료

## 환경
- OS: Windows
- IDE: Visual Studio 2026 Community
- OpenCV: 4.14.0
- 공통 설정: [`OpenCV.props`](OpenCV.props) — 환경변수 `OPENCV_DIR` 기반

## 단원별 구성
각 폴더는 같은 형식으로 정리한다.
- `README.md` — 핵심 개념, 코드 설명, 결과, 막힌 점
- `*.cpp` — 실습 코드 ([`01-main`](01-main/) 템플릿에 단원별 처리 함수를 붙인 형태)
- `result/` — 실행 결과 캡처

## 테스트 이미지
수업에서 제공받은 8비트 raw 이미지를 사용하며, 저작권이 불명확해 레포에는 포함하지 않는다. 파일 형식과 결과 이미지 규칙은 [`images/README.md`](images/README.md)에 정리했다.
