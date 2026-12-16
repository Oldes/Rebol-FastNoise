Rebol [
	purpose: "Specification for the Rebol-FastNoise CI workflow"
]

name: "Rebol-FastNoise CI"
nest: %Rebol-FastNoise.nest
on: [
	push pull_request [branches: [main]]
]
jobs: [
	windows [runs-on: windows-2022 arch: [x64 x86 arm64]]
	linux   [arch: [x64 x86]]
	macos   [arch: [x64 arm64] if-rule: manual]
]
steps: [
	install "32bit gcc" [gcc-multilib g++-multilib] only linux
	cache  @FastNoise
	lib    "Static FastNoise library @ARCH@" %cmake-fastnoise-@ARCH@
	build  "Rebol/FastNoise extension @ARCH@" %fastnoise-@ARCH@ %fastnoise-@OS@-@ARCH@.rebx
	test   %ci-test.r3 skip [windows-x86 windows-arm64 linux-x86]
	upload %*.rebx*
]
