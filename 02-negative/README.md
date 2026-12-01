# 02. 네거티브 이미지

> 기존 main.cpp에 수업에서 제공받은 `Negative()` 함수를 붙여 [`negative.cpp`](negative.cpp)를 만들었다.

**동작** : RAW 영상을 읽어 픽셀마다 밝기를 뒤집고 원본과 네거티브 영상을 창 두 개로 나란히 띄운다.

**환경** : Visual Studio 2026 Community · OpenCV 4.14.0 · Debug / x64

```text
Exe imgData x_size y_size        예) Exe boat.512 512 512
```

## 1. 네거티브 원리

네거티브 영상은 최대 밝기에서 현재 밝기를 뺀 값이다.
8비트 그레이스케일의 최대 밝기는 255라서 식은 `255 - 현재 밝기`가 된다.

| 원래 밝기 | 계산 | 결과 |
|---|---|---|
| 0 (검정) | 255 - 0 | 255 (흰색) |
| 100 | 255 - 100 | 155 |
| 255 (흰색) | 255 - 255 | 0 (검정) |

입력값과 결과값이 둘다 0~255 사이의 값이기에 `uchar`에 그대로 넣어도 범위를 벗어나지 않는다.

```cpp
void Negative(uchar** img, uchar** Result) {
    int i, j;

    for (i = 0; i < ROW; i++)
        for (j = 0; j < COL; j++)
            Result[i][j] = 255 - img[i][j];
}
```

## 2. 01 템플릿에서 바뀐 부분

| 바뀐 부분 | 이유 |
|---|---|
| `int ROW, COL` | `Negative()`가 반복 범위로 쓰기에 전역변수로 두는 값 |
| `uchar** result` 추가 | `Negative()`의 결과를 담는 배열이다. 원본 `img`와 같은 크기로 따로 할당 |
| `cv::Mat cvResult` 추가 | `Negative()` 영상을 사용자 화면에 띄우기 위해 사용하는 버퍼 |
| `Window 창 이름` 분리 | 창 이름이 같으면 한 창에 덮어써지기에 두 영상을 같이 보려고 이름을 나눔 |

실행 흐름은 아래 순서다.

```text
uc_alloc(img) ─► uc_alloc(result) ─► read_ucmatrix(img) ─► Negative(img, result) ─► cv::Mat 2개 ─► 창 2개
```

## 3. 배열과 `cv::Mat`을 따로 두는 이유

`cv::Mat`을 나누는 이유는 화면 출력 때문임. <p>
 -> 창 두 개에 서로 다른 영상을 띄우려면 영상 데이터도 두 개가 있어야 한다.

배열을 나누는 이유는 원본 보존 때문임. <p>
 -> 네거티브는 같은 배열에 덮어써도 반전은 되지만, 원본이 사라져 원본 창에 띄울 수 없다.

## 4. `ROW`, `COL`을 배열 크기와 같게 맞추는 이유

`Negative()`는 전역 `ROW`, `COL`만 보고 반복한다.
배열은 `imgSize`로 할당했으므로 `ROW = imgSize.height`/ `COL = imgSize.width`로 맞춘다.

| `ROW`, `COL` 값 | 결과 |
|---|---|
| 배열보다 큼 | 할당되지 않은 메모리에 접근한다. 크래시가 나거나 쓰레기 값이 나온다 |
| 배열보다 작음 | 일부만 반전된다. 나머지는 `calloc` 초기값 0이라 검게 나온다 |
| 설정 안 함 | 전역 초기값 0이라 반복이 한 번도 돌지 않는다. 네거티브 창이 전부 검정이다 |
| 배열과 같음 | 정상 |

대입은 가로·세로가 0 이하인지 검사한 뒤에 진행하는데 그 이유는 음수나 0이 반복 범위로 들어가는 것을 막기 위함이다.

## 결과

256×256, 512×512 두 크기의 RAW 영상으로 실행했다.
두 크기 모두 원본 창과 Negative 창이 정상 출력됐다.
캡처는 512×512 사물·풍경 영상 두 장으로 남겼다.

```text
Exe fruits.512 512 512
```

![fruits 원본과 네거티브](./result/negative_fruits.png)

```text
Exe jet.512 512 512
```

![jet 원본과 네거티브](./result/negative_jet.png)

## 막힌 점

#### 1) 결과 배열 없이 `img`에 덮어쓰면 원본 창도 반전되고 Negative 창은 검게 나옴

배열을 따로 두는 이유를 확인하려고 `Negative()` 호출만 바꿔서 실행했다.

```cpp
Negative(img, img);   // result 대신 img에 덮어쓰기
```

원본 창(`jet.512`)에 반전된 영상이 나왔고, Negative 창은 전부 검정이었다.

![img에 덮어쓴 결과](./result/overwrite_img.png)

**원인**

`Negative(img, img)`는 `img`의 픽셀을 읽은 자리에 바로 `255 - 값`을 쓴다.
원본 밝기가 사라져서 `img`로 채운 원본 창 `cvImg`에 반전 영상이 들어갔다.

`result`는 할당만 하고 한 번도 값을 쓰지 않았다.
`calloc`이 0으로 초기화한 상태 그대로라서 `result`로 채운 `cvResult`는 전부 밝기 0, 검정이 됐다.

**해결**

결과를 담을 `result` 배열을 원본과 같은 크기로 따로 할당하고 `Negative(img, result)`로 호출한다.
`img`는 읽기만 하고 `result`에만 쓰기 때문에 두 창에 원본과 네거티브 이미지가 각각 출력된다.
