# Missing Semester 2026 · Lecture 2：命令行环境

> 课程：MIT *The Missing Semester of Your CS Education*（IAP 2026）
> 讲次：2/9 · Command-line Environment
> 官方讲义：<https://missing-semester-cn.github.io/2026/command-line-environment/>
> 本地讲义：`E:\cs-learn\missing-semester-master\_2026\command-line-environment.md`
> 整理日期：2026-11-26

---

## 0. 这节课的主线

第一课讲“怎么用命令”，这节课讲 **CLI 程序之间的“约定”**：

```
参数 → 流 → 环境变量 → 返回码 → 信号
```

理解这五样，才能看懂任何脚本、组合任何程序、解释“为什么有时 Ctrl-C 杀不掉”。
后半节转向工程实践：**远程（SSH）、多窗口（tmux）、定制（dotfiles）、终端选择**。

---

## 1. 参数（Arguments）

### 基本语法

| 写法 | 含义 |
|---|---|
| `$0` | 程序名 |
| `$1` … `$9` | 第 1~9 个参数 |
| `$@` | 所有参数（列表） |
| `$#` | 参数个数 |

```bash
ls -l folder/     # 程序 /bin/ls，参数 ['-l', 'folder/']
```

### Flag 约定

| 形式 | 例子 | 说明 |
|---|---|---|
| 短选项 | `-a` | 单字母 |
| 长选项 | `--all` | 全名 |
| 组合 | `-la` = `-l -a` | 短选项可合并 |
| 顺序 | `-la` = `-al` | 通常无关 |
| 终止解析 | `--` | 后面一律当普通参数 |

```bash
touch -- -myfile      # 创建名为 -myfile 的文件
```

常见惯例：`--help`、`--version`、`--verbose`。

### 变长参数 + glob

```bash
mkdir src docs        # 等价于 mkdir src; mkdir docs
rm *.py               # shell 先展开成具体文件名，再传给 rm
```

| 通配符 | 含义 |
|---|---|
| `*` | 任意多个字符 |
| `?` | 恰好一个字符 |
| `{a,b,c}` | 展开成多个参数 |
| `**`（zsh / globstar） | 递归匹配 |

```bash
touch folder/{a,b,c}.py          # → folder/a.py folder/b.py folder/c.py
mv *{.py,.sh} folder             # 移动所有 .py 和 .sh
```

### 拓展

```bash
$#                     # 参数个数
shift                  # 丢弃第一个参数，后面的前移
"$@"                   # 逐个引用参数（保持带空格的参数）
"$*"                   # 拼成一个字符串
${1:-默认值}            # 参数为空时用默认值
getopts                # 解析 -a -b 这类选项
```

---

## 2. 流（Streams）

### 三个标准流

| 流 | 编号 | 用途 |
|---|---|---|
| stdin | 0 | 输入 |
| stdout | 1 | 正常输出（**管道只接这个**） |
| stderr | 2 | 错误/警告（默认不进管道） |

### 管道是“同时运行”的

```console
$ (sleep 15 && cat numbers.txt) | grep -P '^\d$' | sort | uniq &
$ ps | grep -P '(sleep|cat|grep|sort|uniq)'
```

所有进程**立刻启动**，shell 只是把它们的流连起来——不是“先跑完一个再跑下一个”。

### 重定向

```bash
echo "hello" > out.txt        # 覆盖
echo "world" >> out.txt       # 追加
ls foobar 2> errors.txt       # 只重定向 stderr
ls foobar &> all.txt          # stdout + stderr 一起
grep "x" < input.txt          # stdin 来自文件
cmd > /dev/null 2>&1          # 丢弃所有输出
```

```console
$ ls /nonexistent | grep "pattern"
ls: cannot access '/nonexistent': No such file or directory   # 错误仍显示
$ ls /nonexistent 2>/dev/null                                  # 静默
```

### `-` 表示 stdin

```bash
echo "hello" | grep "hello"      # 等价
echo "hello" | grep "hello" -
```

### `fzf`：交互式筛选

```bash
ls | fzf
cat ~/.bash_history | fzf
```

### 拓展

```bash
cmd 2>&1 | tee log        # 合并输出并同时看屏幕
cmd |& grep x             # bash 的 |& = 2>&1 |
stdbuf -oL cmd            # 关闭缓冲，适合实时管道
cmd > out 2> err          # 分别保存
```

---

## 3. 环境变量（Environment variables）

### 赋值与引用

```bash
foo=bar          # 正确：等号两边不能有空格
foo = bar        # ✗ 会被解析成“运行 foo，参数 = 和 bar”
echo "$foo"      # bar
echo '$foo'      # $foo（单引号不展开）
```

### 命令替换与进程替换

```bash
files=$(ls)                        # 命令替换：把 stdout 存进变量
diff <(ls src) <(ls docs)          # 进程替换：把输出当成临时文件
```

### 环境变量 vs 普通变量

```bash
printenv            # 看当前环境变量
export DEBUG=1      # 导出：子进程能继承
unset DEBUG         # 删除
TZ=Asia/Tokyo date  # 只对这条命令生效
```

惯例：环境变量**全大写**（`HOME`、`PATH`、`TZ`），普通变量小写。

### 拓展

```bash
env                  # 查看/临时修改环境
env -i bash          # 干净环境启动
echo $PATH           # 命令搜索路径
export PATH="$PATH:/new/path"   # 追加路径
```

⚠️ 只有 `export` 过的变量才会传给子进程。

---

## 4. 返回码（Return codes）

| 规则 | 说明 |
|---|---|
| `0` | 成功 |
| 非 0 | 失败 |
| `$?` | 上一条命令的返回码 |
| `exit N` | 脚本返回 N |
| `&&` | 前面成功才执行 |
| `\|\|` | 前面失败才执行 |

```bash
grep -q "pattern" file && echo "found"
grep -q "pattern" file || echo "not found"

if grep -q "pattern" file; then
    echo "Found"
fi

while read line; do
    echo "$line"
done < file.txt
```

`if` / `while` 判断的是**命令的返回码**，不是“表达式真假”。

### 拓展

```bash
set -e            # 任一命令失败就退出
set -o pipefail   # 管道中任一失败就算失败
! cmd             # 取反
true / false      # 恒成功 / 恒失败
command -v foo    # 检查命令是否存在（比 which 更标准）
```

---

## 5. 信号（Signals）

### 常用信号

| 信号 | 触发 | 作用 |
|---|---|---|
| `SIGINT` | `Ctrl-C` | 中断（可被捕获） |
| `SIGQUIT` | `Ctrl-\` | 退出 + core dump |
| `SIGTSTP` | `Ctrl-Z` | 暂停（终端版 SIGSTOP） |
| `SIGTERM` | `kill PID` | 请求优雅退出 |
| `SIGKILL` | `kill -9 PID` | **强杀**，不可捕获 |
| `SIGHUP` | 终端关闭 | 挂起，后台进程会死 |
| `SIGSTOP` | — | 暂停，不可捕获 |

### 作业控制

```bash
sleep 1000 &        # 后台运行，$! 得到 PID
jobs                # 列出作业
fg %1               # 前台恢复
bg %1               # 后台恢复
kill -TERM %1       # 按作业号杀
pkill -f sleep      # 按名字杀
```

### 防挂断

```bash
nohup sleep 2000 &      # 忽略 SIGHUP
disown                  # 对已启动的进程
```

### 脚本里捕获信号

```bash
#!/usr/bin/env bash
cleanup() {
    echo "cleaning up..."
    rm -f /tmp/mytemp.*
}
trap cleanup EXIT SIGINT SIGTERM
```

### 拓展

```bash
kill -l             # 列出所有信号
kill -0 PID         # 不发送信号，只检测进程是否存在
wait                # 等子进程结束
Ctrl-Z + bg         # 把正在运行的程序转到后台
```

---

## 6. 远程机器：SSH

```bash
ssh alice@server.mit.edu          # 登录
ssh alice@server ls | wc -l       # ls 在远程，wc 在本地
ssh alice@server 'ls | wc -l'     # 两个都在远程
```

### 密钥认证

```bash
ssh-keygen -a 100 -t ed25519 -f ~/.ssh/id_ed25519
ssh-copy-id -i ~/.ssh/id_ed25519 alice@remote
cat ~/.ssh/id_ed25519.pub | ssh alice@remote 'cat >> ~/.ssh/authorized_keys'
```

- 公钥放服务器 `~/.ssh/authorized_keys`；
- 私钥就是密码，**绝不外传**。

### 传文件

```bash
scp local.txt alice@host:/path/
rsync -av --partial src/ alice@host:/path/   # 增量、可续传
```

### 配置 `~/.ssh/config`

```sshconfig
Host vm
    User alice
    HostName 172.16.174.141
    Port 2222
    IdentityFile ~/.ssh/id_ed25519
    LocalForward 9999 localhost:8888

Host *.mit.edu
    User alice
```

之后 `ssh vm` 即可。

### 拓展

```bash
ssh -N -f -L 9999:localhost:8888 vm    # 后台端口转发
ssh -J jumpbox host                    # 跳板机
mosh host                              # 断线/换网不中断
```

---

## 7. 终端复用：tmux

| 层级 | 说明 |
|---|---|
| Session | 独立工作区 |
| Window | 类似标签页 |
| Pane | 分屏 |

```bash
tmux new -s work     # 新建命名会话
tmux ls              # 列出会话
tmux a -t work       # 重新接入
```

键位（先按 `Ctrl+b`，松开，再按）：

| 键 | 作用 |
|---|---|
| `d` | 分离（detach） |
| `c` | 新建窗口 |
| `n` / `p` | 下 / 上一个窗口 |
| `"` / `%` | 横 / 竖分屏 |
| 方向键 | 切换 pane |
| `z` | 当前 pane 最大化 |
| `[` | 滚动 / 复制模式 |

**价值**：SSH 断线后会话还在，不用 `nohup`。

---

## 8. 定制 Shell（Customizing）

### dotfiles

| 程序 | 配置文件 |
|---|---|
| bash | `~/.bashrc`、`~/.bash_profile` |
| git | `~/.gitconfig` |
| vim | `~/.vimrc` |
| ssh | `~/.ssh/config` |
| tmux | `~/.tmux.conf` |

### 加 PATH

```bash
export PATH="$PATH:/new/path"
```

### 包管理器

| 系统 | 工具 |
|---|---|
| macOS | `brew` |
| Ubuntu/Debian | `apt` |
| Fedora | `dnf` |
| Arch | `pacman` |

### ⚠️ `curl | bash` 的风险

```bash
curl -fsSL https://example.com/install.sh | bash    # 直接执行，危险

curl -fsSL https://example.com/install.sh -o install.sh
less install.sh                                      # 先看
bash install.sh                                      # 再执行
```

### alias

```bash
alias ll="ls -lh"
alias gs="git status"
alias mv="mv -i"          # 覆盖前提示
alias mkdir="mkdir -p"
unalias ll
\ls                       # 临时绕过 alias
alias ll                  # 查看定义
```

alias **不能传中间参数**，复杂逻辑用函数：

```bash
mkcd() { mkdir -p "$1" && cd "$1"; }
```

### 历史搜索

- `Ctrl-R`：反向搜索历史；
- 配 `fzf` 后变成模糊搜索。

### dotfiles 管理

> **放进 Git 仓库 + 用脚本 symlink 到 `~`。**

好处：新机器一分钟配好、多机同步、可回滚。

### 拓展

```bash
PS1='\u@\h:\w\$ '      # 自定义提示符
starship               # 跨 shell 的主题
zsh + oh-my-zsh        # 更丰富的补全/高亮
```

---

## 9. AI in the Shell（2026 新增）

```bash
llm cmd "find all python files modified in the last week"
# → find . -name "*.py" -mtime -7

INSTRUCTIONS="Extract just the username from each line"
llm "$INSTRUCTIONS" < users.txt
```

- **命令生成**：自然语言 → 命令；
- **管道集成**：处理格式不统一的数据（正则很痛苦时）；
- **AI shell**：Claude Code 这类，把英文指令变成多步操作。

---

## 10. 终端模拟器

值得花时间调：字体、配色、快捷键、滚动缓冲、GPU 加速（Alacritty、Ghostty）。

---

## 11. 概念之间的关系

```
参数 ──┬── flags（-a/--all）
       └── globs（* ? {}）── 展开成多个参数

流 ────┬── stdin/stdout/stderr
       ├── 管道 |（连接流，并发执行）
       └── 重定向 > >> < 2> &>

环境变量 ── export ── 子进程继承 ── PATH 决定命令搜索

返回码 ── $? ── && || ── if/while

信号 ── Ctrl-C/Z ── jobs/fg/bg ── kill ── nohup/tmux

SSH + tmux ── 远程工作流
dotfiles ── 把以上配置固化、版本化
```

**一句话串联**：参数告诉程序做什么，流让程序互相说话，环境变量传递上下文，返回码表达成败，信号控制生死——SSH 和 tmux 把这些能力延伸到远程机器，dotfiles 让这套环境可复制。

---

## 12. 建议优先练的 8 个

```bash
# 1. 参数与 glob
touch folder/{a,b,c}.py && rm folder/*.py

# 2. 流与重定向
ls /nonexistent 2>/dev/null; echo $?

# 3. 环境变量
export DEBUG=1; bash -c 'echo $DEBUG'; unset DEBUG

# 4. 返回码
grep -q root /etc/passwd && echo yes || echo no

# 5. 作业控制
sleep 100 &
jobs
kill %1

# 6. 信号
trap 'echo bye' EXIT; sleep 1

# 7. SSH
ssh-keygen -t ed25519
ssh-copy-id user@host

# 8. tmux
tmux new -s work      # Ctrl-b d 分离
tmux a -t work        # 重新接入
```

---

## 13. 我的理解

- 第一课学“工具”，第二课学“工具之间的契约”；
- **返回码和信号**是最容易忽略、但最能解释“为什么脚本行为怪异”的两块；
- **SSH + tmux** 是远程工作的最小组合；
- **dotfiles 版本化**是把所有配置固化成可复制资产的关键一步。

> 参考资料
> - 官方讲义：<https://missing-semester-cn.github.io/2026/command-line-environment/>
> - B 站视频：<https://www.bilibili.com/video/BV1CkArz1E4o/?p=2>
