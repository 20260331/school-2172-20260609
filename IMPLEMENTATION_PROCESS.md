# IMPLEMENTATION_PROCESS

## 1. 背景与目标
初始版本在核心功能上可用，但 QA 反馈指出三类共性问题：
1. 多数输入步骤缺少中途退出机制，误触后难以返回。
2. 字段校验不一致，部分模块输入约束较弱。
3. 学生/课程查询、修改、删除主要依赖主键单查，缺少按其他信息检索能力。

本轮目标是做全量整改，而不是局部修补：统一输入层、统一校验层、统一检索与选择流程，并在此基础上将原本集中在单文件 `main.c` 的逻辑按职责拆分到 `src/` 多模块。

## 2. 设计决策
### 2.1 输入层统一
引入 `InputStatus` 与 `read_line_ex/read_int_ex/read_double_ex`，在任意步骤支持 `/q` 取消。
- `INPUT_OK`：输入有效
- `INPUT_CANCEL`：用户取消
- `INPUT_EOF`：输入结束
- `INPUT_INVALID`：格式错误

### 2.2 校验层统一
新增并全局接入：
- `is_valid_id`：学号/课程号仅允许字母、数字、下划线、短横线
- `is_non_blank_text`：文本不得为纯空白
- `is_valid_plain_text`：姓名、专业、课程名仅允许中文/英文与空格
- `is_valid_gender`：性别仅支持 `男/女/其他`
- 数值边界：学分>0且<=100、容量>0且<=100、成绩0~100

### 2.3 检索层统一
新增学生/课程检索选择器：
- 查询字段可选
- 匹配方式支持精确匹配与包含匹配
- 多结果列表可按序号选择
- 选择阶段支持 `0` 或 `/q` 取消

### 2.4 多模块拆分
按职责将原集中在 `main.c` 的代码拆分到 `src/`：
- `types.h`：通用常量、结构体与枚举
- `storage.[ch]`：内存数组、查找、删除、级联清理
- `input.[ch]`：行/整型/浮点输入与 `/q`、EOF 处理
- `validate.[ch]`：编号、性别、纯文本、UTF-8 校验
- `prompt.[ch]`：通用受验证输入提示与 `confirm_yes_no`
- `search.[ch]`：学生/课程多字段检索与序号选择
- `student.[ch]`、`course.[ch]`、`enrollment.[ch]`、`score.[ch]`：四大业务流程
- `menu.[ch]`：主菜单与 4 个子菜单
- `main.c`：仅保留欢迎语与 `main_menu()` 调用

## 3. 代码实施过程
1. 重写输入函数与校验函数，替换旧输入流程。
2. 将学生与课程的查询、修改、删除改为“检索 -> 选择 -> 执行”。
3. 为新增、修改、选课、退课、录分、查分等流程补齐 `/q` 取消。
4. 修复历史瑕疵：
   - `query_student` 重复判断分支
   - `student_menu` 重复菜单项输出
5. 将原本集中在 `main.c` 的逻辑按职责拆分到 `src/` 多模块（types/storage/input/validate/prompt/search/student/course/enrollment/score/menu），`main.c` 仅作入口。
6. 同步更新 `Dockerfile`、`qa/run_all.sh`、`README.md`、`SELF_TEST.md` 中的构建命令为多文件编译。

## 4. QA 资产升级
### 4.1 回归脚本
- 更新 `qa/run_all.sh`，从 3 组用例扩展到 6 组。
- 编译命令同步为 `gcc -std=c11 -O2 -Wall -Wextra -pedantic -Isrc main.c src/*.c -o course_system`。

### 4.2 用例扩展
- 保留并重录 `case1~case3` 以适配新交互。
- 新增 `case4_cancel_paths`：覆盖多模块 `/q` 取消路径。
- 新增 `case5_multi_search`：覆盖多条件检索与多结果选择。
- 新增 `case6_field_constraints`：覆盖姓名/专业/课程名字符约束与学分/容量上限约束。

### 4.3 断言策略
- 继续采用“关键输出子串断言”，降低菜单文案变动带来的脆弱性。
- 新增对“取消成功”“多结果匹配”关键提示的断言。

## 5. 文档同步
- `README.md`：补充 `/q` 全局取消规则与检索能力说明，同步 `src/` 多模块目录结构与多文件构建命令。
- `SELF_TEST.md`：更新为 6/6 用例与新增覆盖点，构建命令同步为多文件 `gcc … -Isrc main.c src/*.c`。
- 本文件记录本轮整改过程与决策依据，并补充多模块拆分与文档同步说明。

## 6. 验证过程
### 6.1 本地验证
执行：
- `gcc -std=c11 -O2 -Wall -Wextra -pedantic -Werror -Isrc main.c src/*.c -o course_system`
- `./qa/run_all.sh`

结果：6/6 通过。

### 6.2 容器验证
执行：
- `docker compose build --no-cache qa app`
- `docker compose run --rm qa`
- `printf '/q\n' | docker compose run --rm app`

结果：自动化回归通过，交互容器可正常启动与退出。

## 7. 风险与处理
- 风险：多模块拆分后头文件与依赖关系增多，回归风险上升。
  - 处理：以 `types.h` 为基础类型层，业务模块仅依赖 `storage/input/validate/prompt/search`，主入口仅依赖 `menu`，并通过 6 组自动化用例回归覆盖。
- 风险：查询流程升级后输入步骤变长。
  - 处理：统一提示文案并支持 `0`/`/q` 快速取消。
- 风险：字段校验过严导致历史输入不兼容。
  - 处理：采用中等强度规则，仅约束明显非法输入。

## 8. 最终结论
本轮已完成对 QA 反馈问题的全量整改：输入可取消、校验统一、检索升级，并按 `src/` 多模块拆分代码结构；通过本地与容器双路径回归验证，当前版本可直接交付 QA 复测。
