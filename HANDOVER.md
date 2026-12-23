# 인수인계: flagStacker 통합 (2026-12-23)

이 브랜치는 문서 전용이다. main에 합치지 않는다. 끝나면 브랜치를 지운다.

## 결정된 것
- tool 저장소의 역할은 flagStacker로 옮긴다. flagStacker는 stela에 의존한다.
- `stacker`와 `toolStacker`, `flag`와 `toolFlag`를 나누지 않는다. 남는 것은 `stacker`, `flag`, `command`다.
- 2개 이상의 앱에 필요한 기능만 flagStacker에 둔다.
- 옵션 하나에 Flag 하나. 데이터와 동작을 나누지 않는다. if-else로 옵션 이름을 분기하지 않는다. early-return은 WHEN.
- 릴리스는 모든 기능이 정상일 때 한 번에 한다. 그때까지 stela, indep, flagStacker는 커밋 ID로 고정하고 `GIT_SHALLOW FALSE`를 쓴다. 모든 저장소가 같은 ID여야 한다.
  - indep `2ff4d165e5d300abf9bc49729d86188781c1f2e4`
  - stela `b7c4e16cacc1194404e02f7c6023d8bc1ea8e26e`
  - flagStacker `919494285852b2ffa3251e2c117bf7483bff274f`
- 리뷰 요청은 저장소 하나씩: flagStacker, neb(nebularpods), launcher, byeol 순서.

## 현재 상태
| 저장소 | 위치 | 상태 |
|---|---|---|
| flagStacker | `main` `9194942` | push됨. **리뷰는 아직.** 테스트 20개 통과 |
| nebularpods | `wip/merge-stacker` | 기존 CLI 테스트 통과. 리뷰 전 |
| launcher | `wip/merge-stacker` | 테스트 75개 통과. 리뷰 전. main의 `c689361`(명령별 Flag)은 리뷰 완료 |
| byeol | `wip/merge-stacker` | 테스트 1210개 통과(커밋 `8e8ef9a69`). 그 뒤 에러 문구 수정 한 줄을 별도 커밋으로 올렸고, **그 커밋은 전체 테스트로 확인하지 못했다**. 리뷰 전 |
| tool | `main` | 변경 없음. 더 이상 쓰는 곳이 없어지면 정리 대상 |

테스트는 모두 Linux arm64 디버그 빌드 기준이다. Windows, macOS, wasm은 확인하지 않았다.

## 다음 할 일
1. flagStacker CI 확인: run 51307106705, 문서 작성 시점 결과는 build on linux: success, build on windows: success, build on macos: success, check code format with clang-format: skipped (이번에 flex-bison과 테스트 실행을 추가했다)
2. flagStacker 리뷰. 고치면 새 커밋 ID를 세 브랜치의 CMakeLists.txt에 다시 적는다
3. nebularpods, launcher, byeol을 하나씩 리뷰하고 main에 반영한 뒤 브랜치를 지운다
4. byeol의 Windows, wasm 빌드를 CI로 확인
5. byeol 문서의 의존 관계(flagStacker가 stela에 의존)를 고치고, tool 저장소를 정리
6. 전체가 정상이면 커밋 ID를 태그로 바꾸고 한 번에 릴리스

## 리뷰에서 볼 점
- `_onTake(tray, stacker&)`로 바뀌고 const가 빠졌다. 그래서 세 앱의 Flag가 모두 바뀐다.
- 값을 빠뜨린 `--source --format stela`는 거부되지만 에러가 텍스트로 나온다.
- `-`로 시작하는 값을 받는다. 같은 옵션을 반복하면 마지막 값이 이긴다.
- byeol: 인자가 빠진 `-s`가 UNKNOWN_OPTION 에러로 보고된다. 이 에러는 main에서도 문구가 깨져 나오던 것이라 함께 고쳤다. `cli` 복사 시 Flag를 두 번 지우던 문제도 고쳤다.
- launcher: `install`만 쓰면 사용법 대신 "missing argument" 에러가 나온다.

## 주의
- 폰의 `rp watch`는 꺼져 있다. 켜면 대기 중인 `@REVIEW` 주석 커밋(nebularpods `0876d8b`, tool `182d2ff`)이 main에 push된다. 그 의견은 이미 반영했으므로 PC의 해당 커밋은 버리면 된다.
- `rp status`가 `watch: true`라고 해도 믿지 않는다. proot 명령줄의 `max_user_watches`를 watch로 오인한다.
- PC의 리뷰용 clone(for-ai)에 있는 flagStacker와 nebularpods는 통합 이전 버전이다.
- launcher main의 CI 실패(run 51270544623)는 macOS 러너 배정 실패다. 다시 돌리면 된다.
