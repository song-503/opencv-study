#include <opencv2/opencv.hpp>  // OpenCV 명령어 사용
#include <cstdio>  // C언어 표준 입출력 (열기/닫기/읽기/쓰기)
#include <cstdlib> // C언어 표준 유틸리티 (메모리 할당)

typedef unsigned char uchar; // unsigned char 대신 uchar 사용 -> 별칭 부여 (alias)

uchar** uc_alloc(int size_x, int size_y) // size_x [가로/열]  size_y [세로/행]
{
    uchar** m; // m은 포인터 배열의 첫번째 주소를 가리킴
    int i;

    if ((m = (uchar**)calloc(size_y, sizeof(uchar*))) == NULL)
        // 세로 행 개수만큼 포인터 공간 할당 + 0으로 초기화해 할당 성공 여부를 검사 [calloc : 할당 + 0으로 초기화]
    {
        printf("uc_alloc error 1\n");
        exit(0); // 오류메세지 출력 + 정상 종료
    }

    for (i = 0; i < size_y; i++) // C언어의 동적 할당은 1차원 배열만 생성할 수 있음 [2차원 = 1차원 내부에 1차원 배열 생성]
        if ((m[i] = (uchar*)calloc(size_x, sizeof(uchar))) == NULL)
            // i행의 픽셀 공간을 가로 열 개수(size_x)만큼 할당 + 0으로 초기화해 할당 성공 여부를 검사
        {
            printf("uc_alloc error 2\n");
            exit(0); // 오류메세지 출력 + 정상 종료
        }

    return m; // 힙 메모리의 시작주소를 main 함수에 넘겨줌
}

void read_ucmatrix(int size_x, int size_y, uchar** ucmatrix, char* filename)
// 2차원 배열 공간에 디스크에 저장된 원본 파일을 열어 픽셀 값을 하나씩 배열에 채워넣는 과정
{
    int i;
    FILE* f; // fopen_s가 연 파일 스트림을 가리킨다. 이후 fread/fclose는 이 포인터로 파일을 다룬다.

    if ((fopen_s(&f, filename, "rb")) != 0)
        // 파일을 "rb"로 열고 스트림 주소를 f에 저장한 뒤 성공 여부 판단해 반환 [성공시 0 / 실패시 에러코드]
    {
        printf("%s File open Error!\n", filename);
        exit(0); // 0이 아닐 경우 오류 메세지 + 종료
    }

    for (i = 0; i < size_y; i++)
        if (fread(ucmatrix[i], sizeof(uchar), size_x, f) != (size_t)size_x)
            // f 위치에서 sizeof(uchar) 크기의 원소를 size_x개 만큼 읽어 ucmatrix[i]에 저장하고 실제와 갯수 일치 판별
        {
            // 요청한 원소 수 != 실제로 읽은 원소 수
            printf("Data Read Error!\n");
            fclose(f);
            exit(0); // 오류 메세지 출력 -> 열어둔 파일 닫기 + 종료
        }

    fclose(f); // 모든 작업이 끝난 후에 파일 반납
}

void write_ucmatrix(int size_x, int size_y, uchar** ucmatrix, char* filename)
// 2차원 배열에 이미 데이터가 가득차 있고 픽셀 값을 꺼내 결과 파일로 내보내 저장
{
    int i;
    FILE* f; // fopen_s가 연 파일 스트림을 가리킨다.

    if ((fopen_s(&f, filename, "wb")) != 0)
        // 파일을 "wb"로 열고 스트림 주소를 f에 저장한 뒤 성공 여부 판단해 반환 [성공시 0 / 실패시 에러코드]
    {
        printf("%s File open Error!\n", filename);
        exit(0); // 0이 아닐 경우 오류 메세지 + 종료
    }

    for (i = 0; i < size_y; i++)
        if (fwrite(ucmatrix[i], sizeof(uchar), size_x, f) != (size_t)size_x)
            // ucmatrix[i]의 원소 size_x개를 f에 쓰고, 실제로 쓴 개수와 일치하는지 판별
        {
            printf("Data Write Error!\n");
            fclose(f);
            exit(0);  // 오류 메세지 출력 -> 열어둔 파일 닫기 + 종료
        }

    fclose(f); // 모든 작업이 끝난 후에 파일 반납
}

// 모자이크 : 영상을 Block x Block 블록으로 나누고, 블록 안 픽셀을 전부 그 블록의 평균 밝기로 채운다.
// [수업 코드에서 인덱스 2곳 수정]
//   합산 : img[i+y][i+x]  -> img[i+y][j+x]   (열 시작점은 j)
//   쓰기 : out[i+x][j+x]  -> out[i+y][j+x]   (행 오프셋은 y)
// 경계 검사가 없으므로 ROW, COL이 Block으로 나누어떨어져야 한다. (main에서 검사)
void mosaic(uchar** img, uchar** out, int ROW, int COL, int Block) {
    int i, j, x, y;
    int tmp, count; // tmp : 블록 픽셀 합 (uchar로 더하면 255에서 넘치므로 int)

    for (i = 0; i < ROW; i += Block) {          // i : 블록의 시작 행 (Block 단위로 점프)
        for (j = 0; j < COL; j += Block) {      // j : 블록의 시작 열 (Block 단위로 점프)

            // 1단계 : 블록 안 픽셀을 모두 더해 평균을 구한다.
            tmp = 0;
            count = 0;
            for (y = 0; y < Block; y++) {       // y : 블록 안 행 위치 (0 ~ Block-1)
                for (x = 0; x < Block; x++) {   // x : 블록 안 열 위치 (0 ~ Block-1)
                    tmp += img[i + y][j + x];   // 실제 좌표 = 블록 시작점 + 블록 안 위치
                    count++;
                }
            }
            tmp /= count; // 평균 밝기 (0~255 범위 유지)

            // 2단계 : 같은 블록 범위를 평균값으로 채운다.
            // 평균은 블록을 다 더한 뒤에야 나오므로 읽기와 쓰기를 따로 돈다.
            for (y = 0; y < Block; y++) {
                for (x = 0; x < Block; x++) {
                    out[i + y][j + x] = tmp;
                }
            }
        }
    }
}

int main(int argc, char* argv[])
// argc : 명령 인수 개수 (실행 파일 이름 포함), argv : 각 인수 문자열
// 실행 인수 : 파일명 가로 세로 블록크기   예) boat.512 512 512 16
{
    int i, j;
    int block;           // 모자이크 블록 한 변의 픽셀 수

    cv::Mat cvImg;       // 원본 영상 출력용
    cv::Mat cvResult;    // 모자이크 영상 출력용

    cv::Size imgSize;    // 가로와 세로 크기를 객체로 묶어 관리

    uchar** img;         // 원본 픽셀 배열
    uchar** result;      // 모자이크 결과 픽셀 배열

    if (argc != 5)  // 인자가 정확히 5개(실행파일, 파일명, 가로, 세로, 블록크기)가 아니면 오류메세지 + 종료
    {
        printf("Exe imgData x_size y_size block_size \n");
        exit(0);
    }

    imgSize.width = atoi(argv[2]);   // argv[2] : 파일의 가로 길이
    imgSize.height = atoi(argv[3]);  // argv[3] : 파일의 세로 길이
    block = atoi(argv[4]);           // argv[4] : 블록 한 변의 크기

    if (imgSize.width <= 0 || imgSize.height <= 0 || block <= 0)
        // 가로, 세로, 블록 크기 중 하나라도 0 이하이거나 숫자가 아닌 경우 (atoi는 변환 실패 시 0을 반환)
    {
        printf("Invalid width/height/block: %s, %s, %s\n", argv[2], argv[3], argv[4]);
        exit(0);
    }

    if (imgSize.width % block != 0 || imgSize.height % block != 0)
        // mosaic()은 경계 검사가 없어서, 나누어떨어지지 않으면 마지막 블록이 배열 밖에 접근한다.
    {
        printf("block_size must divide width and height: %d x %d, block %d\n",
            imgSize.width, imgSize.height, block);
        exit(0);
    }

    img = uc_alloc(imgSize.width, imgSize.height);
    // 가로x세로 크기의 2차원 배열을 생성하고 힙에 할당 + 0으로 초기화한 뒤 시작주소를 img에 저장

    result = uc_alloc(imgSize.width, imgSize.height);
    // 결과를 담을 배열을 원본과 '같은 크기'로 따로 할당

    read_ucmatrix(imgSize.width, imgSize.height, img, argv[1]);
    // argv[1]에 있는 .raw 파일을 열어 2차원 백지 배열 img에 데이터를 채워넣음

    mosaic(img, result, imgSize.height, imgSize.width, block);
    // 인자 순서는 (ROW, COL) = (세로, 가로). width를 먼저 넣으면 직사각형 영상에서 배열 밖 접근이 생긴다.

    cvImg = cv::Mat(imgSize.height, imgSize.width, CV_8UC1);
    cvResult = cv::Mat(imgSize.height, imgSize.width, CV_8UC1);
    // OpenCV창에 띄우기 위해 8비트 1채널(CV_8UC1) cv::Mat 버퍼를 원본용, 결과용으로 각각 생성

    for (i = 0; i < imgSize.height; i++)     // i는 행(세로) 인덱스
        for (j = 0; j < imgSize.width; j++)  // j는 열(가로) 인덱스
        {
            cvImg.at<uchar>(i, j) = img[i][j];       // 행렬의 기준은 무조건 (y,x) -> 바뀔 경우 출력 오류
            cvResult.at<uchar>(i, j) = result[i][j];
        }

    // 창 이름이 같으면 같은 창에 덮어써지므로 원본과 결과의 이름을 다르게 준다.
    cv::namedWindow(argv[1], cv::WINDOW_AUTOSIZE);
    cv::namedWindow("Mosaic", cv::WINDOW_AUTOSIZE);

    cv::imshow(argv[1], cvImg);
    cv::imshow("Mosaic", cvResult);
    // 앞서 만든 창에 영상 데이터를 연결 (실제 그리기는 waitKey에서 일어남)

    cv::waitKey(0);
    // 키 입력까지 무한 대기하면서 쌓인 창 이벤트를 처리 -> 이때 화면에 실제로 그려짐

    cv::destroyAllWindows(); // 열린 창을 모두 닫음 (cv::Mat 영상 메모리는 해제하지 않음)

    getchar(); getchar(); // 사용자의 엔터 입력 2번을 기다림

    return 0; // 정상 종료
}
