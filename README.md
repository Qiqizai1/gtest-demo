# gtest (Google Test) 课堂演示项目（MinGW / Dev-Cpp 版）

基于本机 Dev-Cpp 自带的 MinGW g++ 4.9.2，使用 gtest 1.10.0 源码现场编译静态库，再跑测试。**无需安装 Visual Studio、无需 CMake。**

## 一、目录结构

```
gtest-demo
├── build.ps1                        # 一键构建 + 运行脚本（PowerShell）
├── README.md
├── src                              # 被测源码
│   ├── Calculator.h / .cpp          # 计算器：加/减/乘/除/阶乘
│   └── StringUtil.h / .cpp          # 字符串工具：反转/判空/首字母大写
├── test                             # gtest 测试用例
│   ├── main.cpp                     # 测试入口 InitGoogleTest + RUN_ALL_TESTS
│   ├── CalculatorTest.cpp
│   └── StringUtilTest.cpp
└── thirdparty
    └── gtest-src\googletest         # gtest 1.10.0 源码（gitee 镜像克隆）
```

## 二、运行方式

### 方式 1：PowerShell 一键脚本（推荐）
1. 在项目根目录 `gtest-demo` 打开 PowerShell。
2. 执行：
   ```powershell
   powershell -ExecutionPolicy Bypass -File .\build.ps1
   ```
3. 脚本会自动：编 gtest 静态库 → 编被测源码和测试 → 链接出 `build\gtest-demo.exe` → 运行测试。

### 方式 2：手动命令行（等价于脚本步骤）
先把 MinGW 加入 PATH（或在 Dev-Cpp 编译器目录下执行）：
```powershell
$env:PATH = "C:\Program Files (x86)\Dev-Cpp\MinGW64\bin;$env:PATH"
```

编译 gtest 库：
```powershell
g++ -std=c++11 -O2 -Wall -static -static-libgcc -static-libstdc++ `
  -c thirdparty\gtest-src\googletest\src\gtest-all.cc `
  -I thirdparty\gtest-src\googletest\include -I thirdparty\gtest-src\googletest `
  -o build\obj\gtest-all.o
ar rcs build\lib\libgtest.a build\obj\gtest-all.o
```

编译并链接测试程序：
```powershell
g++ -std=c++11 -O2 -Wall -static -static-libgcc -static-libstdc++ `
  src\Calculator.cpp src\StringUtil.cpp test\main.cpp test\CalculatorTest.cpp test\StringUtilTest.cpp `
  -I src -I thirdparty\gtest-src\googletest\include -I thirdparty\gtest-src\googletest `
  -L build\lib -lgtest -o build\gtest-demo.exe
```

运行：
```powershell
build\gtest-demo.exe
```

### 方式 3：Dev-Cpp IDE 里运行
1. Dev-Cpp → 新建「工程」，把 `src\*.cpp`、`test\*.cpp` 加入工程。
2. 工程选项/编译器参数里加入：
   - 包含目录：`thirdparty\gtest-src\googletest\include`、`thirdparty\gtest-src\googletest`、`src`
   - 链接库：`build\lib\libgtest.a`，并勾选静态链接 `-static -static-libgcc -static-libstdc++`
3. 先按方式 2 编出 `libgtest.a`，再在 Dev-Cpp 里编译运行。

## 三、演示的 gtest 知识点

| 知识点 | 对应代码 |
|---|---|
| `TEST(测试套件, 用例)` 定义用例 | 各 `*Test.cpp` |
| 等值断言 `EXPECT_EQ` / `ASSERT_EQ` | CalculatorTest、StringUtilTest |
| 比较断言 `EXPECT_GT` | CalculatorTest.Multiply |
| 布尔断言 `EXPECT_TRUE / EXPECT_FALSE` | StringUtilTest.IsBlank |
| 异常断言 `EXPECT_THROW / ASSERT_THROW` | DivideByZeroThrows、FactorialNegativeThrows |
| 测试入口 `InitGoogleTest` + `RUN_ALL_TESTS` | test\main.cpp |

## 四、预期结果
- 共 **10 个用例**，全部 `[ PASSED ]`，退出码 0。
- 控制台示例：
  ```
  [==========] Running 10 tests from 2 test suites.
  [  PASSED  ] 10 tests.
  ```

## 五、常见问题
- **找不到 g++**：确认 Dev-Cpp 已安装，脚本会自动使用 `C:\Program Files (x86)\Dev-Cpp\MinGW64\bin`；也可把该目录加到系统 PATH。
- **链接报未定义引用（gtest 相关）**：务必链上 `build\lib\libgtest.a`，并加 `-static`。
- **头文件找不到**：检查两条 gtest 包含路径（`include` 和 `googletest` 根目录）都加了。
- 本机 `D:\zh\Library\lib` 下的 `gtest.lib` 是 MSVC 版，**不能**和本 MinGW g++ 混用，本项目已改用源码现场编译的 `libgtest.a`。
