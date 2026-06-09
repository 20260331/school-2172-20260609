# IMPLEMENTATION_PROCESS

## 1. 背景与目标
初始版本在核心功能上可用，但 QA 反馈指出三类共性问题：
1. 多数输入步骤缺少中途退出机制，误触后难以返回。
2. 字段校验不一致，部分模块输入约束较弱。
3. 学生/课程查询、修改、删除主要依赖主键单查，缺少按其他信息检索能力。

本轮目标是做全量整改，而不是局部修补：统一输入层、统一校验层、统一检索与选择流程。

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

## 3. 代码实施过程
1. 重写 `main.c` 输入函数与校验函数，替换旧输入流程。
2. 将学生与课程的查询、修改、删除改为“检索 -> 选择 -> 执行”。
3. 为新增、修改、选课、退课、录分、查分等流程补齐 `/q` 取消。
4. 修复历史瑕疵：
   - `query_student` 重复判断分支
   - `student_menu` 重复菜单项输出

## 4. QA 资产升级
### 4.1 回归脚本
- 更新 `qa/run_all.sh`，从 3 组用例扩展到 6 组。

### 4.2 用例扩展
- 保留并重录 `case1~case3` 以适配新交互。
- 新增 `case4_cancel_paths`：覆盖多模块 `/q` 取消路径。
- 新增 `case5_multi_search`：覆盖多条件检索与多结果选择。
- 新增 `case6_field_constraints`：覆盖姓名/专业/课程名字符约束与学分/容量上限约束。

### 4.3 断言策略
- 继续采用“关键输出子串断言”，降低菜单文案变动带来的脆弱性。
- 新增对“取消成功”“多结果匹配”关键提示的断言。

## 5. 文档同步
- `README.md`：补充 `/q` 全局取消规则与检索能力说明。
- `SELF_TEST.md`：更新为 6/6 用例与新增覆盖点。
- 本文件记录本轮整改过程与决策依据。

## 6. 验证过程
### 6.1 本地验证
执行：
- `gcc -std=c11 -O2 -Wall -Wextra -pedantic -Werror main.c -o course_system`
- `./qa/run_all.sh`
结果：6/6 通过。

### 6.2 容器验证
执行：
- `docker compose build --no-cache qa app`
- `docker compose run --rm qa`
- `printf '/q\n' | docker compose run --rm app`
结果：自动化回归通过，交互容器可正常启动与退出。

## 7. 风险与处理
- 风险：单文件内新增逻辑较多，回归风险上升。
  - 处理：新增专项用例覆盖取消路径与多结果路径。
- 风险：查询流程升级后输入步骤变长。
  - 处理：统一提示文案并支持 `0`/`/q` 快速取消。
- 风险：字段校验过严导致历史输入不兼容。
  - 处理：采用中等强度规则，仅约束明显非法输入。

## 8. 最终结论
本轮已完成对 QA 反馈问题的全量整改：输入可取消、校验统一、检索升级，并通过本地与容器双路径回归验证；当前版本可直接交付 QA 复测。

---

## 9. 代码重构（模块化拆分）

### 9.1 重构背景与目标
功能整改完成后，所有业务逻辑（学生、课程、选课、成绩）以及输入校验、检索选择、结果输出全部堆在单个 `main.c` 中（约1500行），存在以下问题：
- 模块边界模糊，学生、课程、选课代码相互交织
- 全局数据与各业务函数高度耦合，不利于后续扩展（如增加教师模块、持久化等）
- 单文件过大，排查问题时定位成本高
- 内部辅助函数（如 `remove_*_at`）与对外接口混杂，可见性不清晰

重构目标：在**不改变任何现有功能**的前提下，按业务职责将代码拆分到独立模块，使结构清晰、依赖明确、便于维护扩展。

### 9.2 模块划分方案
| 文件 | 职责 | 对外接口 |
|------|------|----------|
| `common.h/.c` | 公共层：常量宏、数据结构定义（Student/Course/Enrollment）、枚举类型、全局数组与计数、输入输出基础函数、校验函数、提示交互函数 | `trim_newline`、`read_line_ex`、`read_int_ex`、`read_double_ex`、`is_valid_score`、`is_valid_id`、`is_non_blank_text`、`is_valid_gender`、`is_valid_plain_text`、`handle_input_eof`、`print_operation_cancelled`、`contains_substr`、`prompt_validated_id`、`prompt_plain_text`、`prompt_gender`、`prompt_positive_int`、`prompt_positive_double`、`prompt_score`、`confirm_yes_no` |
| `student.h/.c` | 学生模块：学生数据查找、多字段检索选择、CRUD、输出、菜单 | `find_student_index`、`pick_student_by_search`、`print_student_brief`、`add_student`、`query_student`、`modify_student`、`delete_student`、`list_students`、`student_menu` |
| `course.h/.c` | 课程模块：课程数据查找、多字段检索选择、CRUD、输出、菜单 | `find_course_index`、`pick_course_by_search`、`print_course_brief`、`add_course`、`query_course`、`modify_course`、`delete_course`、`list_courses`、`course_menu` |
| `enrollment.h/.c` | 选课/成绩模块：选课记录查找、级联删除、选课/退课、已选课程查询、成绩录入/查询、对应菜单 | `find_enrollment_index`、`delete_enrollments_by_student`、`delete_enrollments_by_course`、`enroll_course`、`drop_course`、`list_student_courses`、`enrollment_menu`、`input_score`、`query_scores`、`score_menu` |
| `main.c` | 仅保留 `main_menu` 与 `main` 入口 | - |
| `Makefile` | 统一多文件编译规则（输出目标 `course_system`，源文件为 main.c/common.c/student.c/course.c/enrollment.c） | - |

### 9.3 关键设计原则
1. **功能零变更**：所有业务逻辑、输出文本、校验规则、交互流程与重构前完全一致
2. **可见性控制**：模块内部使用的辅助函数（如 `remove_student_at`、`student_field_match`、`consume_remaining_line`）保持 `static`，不从头文件暴露
3. **依赖单向**：`common` 不依赖任何业务模块；`student`/`course`/`enrollment` 依赖 `common`；`enrollment` 调用 `student`/`course` 的查找接口；`student`/`course` 调用 `enrollment` 的级联删除接口
4. **全局状态集中**：三个数据数组与计数变量统一定义在 `common.c` 中，通过 `extern` 在头文件声明供各模块共享
5. **头文件保护**：所有 `.h` 文件使用 `#ifndef/#define/#endif` 防止重复包含

### 9.4 编译配置更新
- 新增 `Makefile`：支持 `make` 一键编译、`make clean` 清理
- 更新 `qa/run_all.sh`：编译命令从单文件改为多文件链接
- 更新 `Dockerfile`：编译命令同步更新为多文件链接

编译命令：
```bash
make
# 等价于：
gcc -std=c11 -O2 -Wall -Wextra -pedantic main.c common.c student.c course.c enrollment.c -o course_system
```

### 9.5 重构收益
- 学生模块改动只需查看 `student.c`，课程模块改动只需查看 `course.c`，互不干扰
- 公共工具函数集中管理，避免重复实现
- 新增模块（如教师、班级）只需新增对应 `.h/.c` 文件，无需改动已有模块
- 编译时可独立编译各 `.c` 为 `.o`，增量编译加快构建速度
- 代码可读性提升，新人上手成本降低
