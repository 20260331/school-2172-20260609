# C 语言学生选课系统

## 项目简介
本项目是一个基于 C 语言开发的命令行选课系统，采用模块化多文件架构，将学生、课程、选课、成绩四大业务模块分离，公共工具函数统一收敛。系统覆盖学生信息管理、课程信息管理、选课/退课、成绩录入与成绩查询，适用于教学演示与基础后端能力验证。

## 功能列表
- 学生信息管理：添加、查询、修改、删除、查看全部学生
- 课程信息管理：添加、查询、修改、删除、查看全部课程
- 选课操作：学生选课、学生退课、查询学生已选课程
- 成绩管理：录入成绩、查询成绩
- 检索升级：学生/课程查询、修改、删除支持多字段检索（精确匹配 + 包含匹配）
- 取消机制：任意输入步骤可输入 `/q` 取消当前操作并返回上一级
- 数据一致性：删除学生/课程时级联删除相关选课记录
- 交互语言：菜单、提示、错误信息、结果输出全部中文

## 技术实现说明
- 语言标准：C11
- 数据结构：结构体数组（运行期间内存有效，不做文件持久化）
- 模块化架构：按业务职责拆分多文件，公共层与业务层解耦
- 关键结构体：
  - `Student`：学号、姓名、性别、专业
  - `Course`：课程号、课程名、学分、容量、已选人数
  - `Enrollment`：学号、课程号、成绩状态、成绩值
- 关键规则：
  - 学号与课程号唯一
  - 不允许重复选课
  - 课程满员不可继续选课
  - 仅已选课程可录入成绩（0~100）

## 项目文件结构

```
.
├── main.c              # 程序入口与主菜单
├── common.h / common.c # 公共层：常量、数据结构、全局变量、输入输出、校验、提示工具
├── student.h / student.c   # 学生模块：学生CRUD、搜索选择、学生菜单
├── course.h / course.c     # 课程模块：课程CRUD、搜索选择、课程菜单
├── enrollment.h / enrollment.c # 选课/成绩模块：选课退课、成绩录入查询、对应菜单
├── Makefile            # 多文件编译配置
├── Dockerfile          # Docker镜像构建
├── docker-compose.yml  # Docker Compose编排
└── qa/                 # 自动化测试用例与脚本
    ├── run_all.sh
    ├── cases/
    └── expected/
```

### 模块职责说明
| 模块 | 职责 | 对外接口 |
|------|------|----------|
| common | 全局常量定义、数据结构、全局状态、通用输入/校验/提示工具 | `trim_newline`、`read_line_ex`、`read_int_ex`、`read_double_ex`、`is_valid_score`、`is_valid_id`、`is_valid_gender`、`is_valid_plain_text`、`handle_input_eof`、`print_operation_cancelled`、`contains_substr`、`prompt_validated_id`、`prompt_plain_text`、`prompt_gender`、`prompt_positive_int`、`prompt_positive_double`、`prompt_score`、`confirm_yes_no` |
| student | 学生数据的增删改查、多字段检索选择、学生菜单 | `find_student_index`、`pick_student_by_search`、`print_student_brief`、`add_student`、`query_student`、`modify_student`、`delete_student`、`list_students`、`student_menu` |
| course | 课程数据的增删改查、多字段检索选择、课程菜单 | `find_course_index`、`pick_course_by_search`、`print_course_brief`、`add_course`、`query_course`、`modify_course`、`delete_course`、`list_courses`、`course_menu` |
| enrollment | 选课/退课、成绩录入/查询、选课菜单与成绩菜单、级联删除 | `find_enrollment_index`、`delete_enrollments_by_student`、`delete_enrollments_by_course`、`enroll_course`、`drop_course`、`list_student_courses`、`enrollment_menu`、`input_score`、`query_scores`、`score_menu` |

## 🚀 快速启动
### 方式一：本地直接编译运行
```bash
# 使用 Makefile 编译
make

# 或手动编译（多文件链接）
gcc -std=c11 -O2 -Wall -Wextra -pedantic main.c common.c student.c course.c enrollment.c -o course_system

# 运行
./course_system
```

### 方式二：Docker Compose 启动交互服务（推荐）
```bash
docker compose run --rm --build app
```

### 方式三：Docker Compose 一键自动化测试（QA 推荐）
```bash
docker compose run --rm qa
```

## Docker Compose 启动与测试说明
- `app` 服务：建议使用 `docker compose run --rm app` 进入交互模式，输入体验更稳定，退出后容器自动清理。
- `qa` 服务：执行 `qa/run_all.sh`，自动喂入测试用例并断言关键输出，失败时返回非 0 退出码。

## 输入与取消规则
- 在菜单中输入 `/q`：返回上一级菜单；在主菜单输入 `/q`：直接退出系统。
- 在字段输入时输入 `/q`：取消当前业务操作，不会写入或修改数据。
- 学号/课程号仅允许字母、数字、下划线、短横线。
- 性别仅支持 `男`、`女`、`其他`。
- 姓名、专业、课程名仅支持中文/英文和空格，不允许数字与特殊符号。
- 课程学分与课程容量必须大于 0 且不超过 100。

## 菜单说明与使用示例
主菜单：
1. 学生信息管理
2. 课程信息管理
3. 选课操作
4. 成绩管理
0. 退出系统

示例流程（最小闭环）：
1. 添加学生 `S001`
2. 添加课程 `C001`
3. 学生 `S001` 选择 `C001`
4. 为 `S001-C001` 录入成绩
5. 查询成绩并退出系统

## 常见问题
### 1. 输入数字时提示“输入无效”
原因：输入了非数字字符（如字母、空输入）。
处理：按提示重新输入合法整数或小数。

### 2. 选课失败并提示“课程容量已满”
原因：课程已达到容量上限。
处理：退课后释放名额，或修改课程容量（不得小于已选人数）。

### 3. 提示“该学生已选该课程，请勿重复选课”
原因：重复提交同一学生与课程组合。
处理：无需重复选课，直接进行成绩录入或查询。

### 4. 录入成绩时提示“未找到对应选课记录”
原因：学生未选该课程，或选课记录已因删除学生/课程而级联移除。
处理：先确认选课关系存在，再录入成绩。

### 5. 查询结果有多条时怎么操作
处理：系统会输出序号列表，按序号选择目标记录继续查询、修改或删除；输入 `0` 或 `/q` 可取消选择。
