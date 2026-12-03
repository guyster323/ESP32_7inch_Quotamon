# README 영상과 계정 수별 화면 검증

각 언어의 README는 해당 언어의 LCD와 자막을 담은 MP4, 반복 GIF, 정지 PNG를 제공합니다. 16개 언어의 에셋은 `assets/readme/`에 있습니다.

| 구간 | 내용 |
|---|---|
| 0~5초 | Codex 3계정·Cursor·Copilot의 캐릭터, 리셋권 총개수와 가까운 만료 두 건, 플랜 막대 |
| 5~8초 | 홈 카드의 리셋권 총개수와 그 아래 가장 빠른 만료·다음 만료 두 건 강조 |
| 8~11초 | 홈 화면의 언어 선택과 설정 진입 |
| 11~18초 | 예약 사용, 시각 터치, `2330` 숫자 입력, `23:30` 초안 반영 |
| 18~24초 | 저장, 예시 시각의 화면 끄기, 터치 점등 |

화면은 펌웨어와 공유하는 `native/ui.cpp`에서 생성합니다. 영상은 1200×900, 10fps, 24초이며 LCD 영역은 원래 해상도 800×480로 붙입니다. UI는 모의 데이터이며 실제 계정·프로세스·기기에 접근하지 않습니다. 화면 끄기·터치 점등은 시뮬레이션으로 표시합니다. 실제 보드 시험 결과는 [별도 기록](screen-schedule-hardware.json)에 있습니다.

[플레이어 HTML](../assets/readme/index.html)은 로컬 HTTP 서버나 파일에서 열어 언어를 바꿀 수 있습니다. GitHub README에서는 직접 연결된 MP4·GIF를 엽니다. 생성 프레임·파일 해시·언어·모의 여부는 [media.json](../assets/readme/media.json)에 기록합니다. 자막에는 Noto Sans KR, SC, JP, Devanagari, Bengali, Arabic을 사용합니다. [글꼴 라이선스](../THIRD_PARTY_NOTICES.md)

## 재생성·검증

네이티브 의존성과 `.tools/fonts`의 Noto Sans KR/SC Medium 및 Devanagari·Bengali·Arabic 원본을 준비합니다. LCD 글꼴 생성에 사용한 파일과 같습니다. Noto Sans JP는 미디어 생성기가 고정 커밋에서 내려받고 SHA-256으로 검사합니다. 자막은 Chromium에서 결합 문자를 렌더링합니다. Windows에 Edge가 있으면 해당 실행 파일을 사용합니다.

```powershell
tools\build_native.cmd
python -m pip install Pillow==12.3.0 imageio-ffmpeg==0.6.0 fonttools playwright==1.63.0 python-bidi==0.6.7
python -m playwright install chromium
python tools/generate_readme_media.py
python tools/verify_readme_media.py
python tools/verify_account_layouts.py
```

미디어 검사는 16개 언어 파일의 해시, README 링크, GIF 길이, 화면 내 캐릭터 픽셀 변화, 화면이 꺼졌다가 다시 켜지는 프레임을 확인합니다. 브라우저에서는 각 MP4의 재생, 프레임 변화, 언어 전환, 처음부터 재생, 430px 배치를 검사합니다. `--language ko`로 한 언어를 미리 생성할 수 있습니다. 매니페스트와 플레이어는 전체 생성 때 갱신됩니다.

## 선택한 계정 수별 배치

기존 UI가 개수별 배치를 지원하므로 제품 배치는 변경하지 않았습니다. 한 화면에 최대 5개, 전체 최대 20개이며 초과분은 페이지로 이동합니다.

| 선택 개수 | 기존 배치 | 렌더 예시 |
|---|---|---|
| 0개 | 계정 선택 안내 | [화면](../visuals/account-counts/home-0.png) |
| 1개 | 전체 폭 카드 1개 | [화면](../visuals/account-counts/home-1.png) |
| 2개 | 가로 2열 | [화면](../visuals/account-counts/home-2.png) |
| 3개 | 가로 3열 | [화면](../visuals/account-counts/home-3.png) |
| 4개 | 2×2 | [화면](../visuals/account-counts/home-4.png) |
| 5개 | 위 3개·아래 2개 | [화면](../visuals/account-counts/home-5.png) |

0~5개 선택에서 카드 개수·화면 경계·겹침 없음·각 카드의 올바른 상세 이동·복귀·사용량 갱신 시 위젯 유지, 비연속 계정 선택을 검사합니다. 6개와 20개는 마지막 페이지, 선택을 줄였을 때 페이지 범위 복구까지 검사합니다. [자동 검사 결과](../visuals/account-counts/checks.json)는 실제 공유 LVGL과 포인터 드라이버를 사용하며 실물 촬영이 아닙니다.
