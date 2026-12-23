<!--
New project validated? Update:
  1. "validated" and "best score" badges
  2. Projects: card, score (assets/score-XXX.svg), 👤 Solo / 👥 Duo / 👥 Group of 3
  3. "Currently working on": remove the line
  4. Journey: new step, date, "done" class
  5. Usage: new line
  6. Skills: anything new
Other score: copy an SVG from assets/ and change the number (2 places).
-->

<div align="center">

<img src="https://capsule-render.vercel.app/api?type=waving&color=0:0f0c29,50:302b63,100:24243e&height=180&section=header&text=42cursus&fontSize=70&fontColor=ffffff&animation=fadeIn&fontAlignY=38" alt="42cursus" width="100%">

![School](https://img.shields.io/badge/school-42-000000?style=for-the-badge&logo=42&logoColor=white)
![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![Python](https://img.shields.io/badge/Python-3776AB?style=for-the-badge&logo=python&logoColor=white)
![Norm](https://img.shields.io/badge/code%20style-Norm-302b63?style=for-the-badge)

![Projects](https://img.shields.io/badge/validated-5-8b5cf6?style=flat-square)
![Best](https://img.shields.io/badge/best%20score-125%2F100-047857?style=flat-square)
![Status](https://img.shields.io/badge/status-in%20progress-38bdf8?style=flat-square)

<br>

[About](#-about) · [Projects](#-projects) · [Journey](#-journey) · [Skills](#-skills) · [Usage](#-usage) · [Author](#-author)

</div>

<br>

## ✦ About

[**42**](https://42.fr) is a peer-to-peer programming school: no teachers, no lectures. You learn by building projects, reading documentation and reviewing each other's code.

The curriculum starts with **C** and the fundamentals of how computers really work, then moves on to systems programming, algorithms, graphics, networking and beyond. This repository gathers my work as I go through it.

<br>

## ✦ Projects

<sub>👤 solo &nbsp;·&nbsp; 👥 group &nbsp;·&nbsp; ✓ mandatory part &nbsp;·&nbsp; ★ bonus validated</sub>

<table>
<tr>
<td width="50%" valign="top">
<h3>📚 <a href="./libft">libft</a></h3>
<img src="./assets/score-100.svg" alt="100/100" height="30">
<p>My own C standard library, rebuilt from scratch.</p>
<p><sub>👤 Solo</sub></p>
<p><code>C</code> <code>memory</code> <code>linked lists</code></p>
</td>
<td width="50%" valign="top">
<h3>🖨️ <a href="./ft_printf">ft_printf</a></h3>
<img src="./assets/score-100.svg" alt="100/100" height="30">
<p><code>printf</code>, re-implemented.</p>
<p><sub>👤 Solo</sub></p>
<p><code>variadic</code> <code>formatting</code></p>
</td>
</tr>
<tr>
<td width="50%" valign="top">
<h3>📄 <a href="./get_next_line">get_next_line</a></h3>
<img src="./assets/score-100.svg" alt="100/100" height="30">
<p>Reads a file one line at a time.</p>
<p><sub>👤 Solo</sub></p>
<p><code>static</code> <code>file descriptors</code></p>
</td>
<td width="50%" valign="top">
<h3>🔀 <a href="./push_swap">push_swap</a></h3>
<img src="./assets/score-125.svg" alt="125/100" height="30">
<p>Sorts a stack in as few moves as possible.</p>
<p><sub>👥 Duo · with <b>edolemai</b></sub></p>
<p><code>algorithms</code> <code>complexity</code> <code>bonus</code></p>
</td>
</tr>
<tr>
<td colspan="2" valign="top">
<h3>🎓 <a href="./Exam%20Rank%2002">Exam Rank 02</a></h3>
<img src="./assets/score-100.svg" alt="100/100" height="30">
<p>C exam, with my practice exercises (levels 1 to 4).</p>
<p><sub>👤 Solo</sub></p>
<p><code>C</code> <code>exam</code> <code>strings</code> <code>linked lists</code></p>
</td>
</tr>
</table>

> [!TIP]
> **push_swap** earned **125/100**: all mandatory tests plus the full bonus, with the adaptive strategy staying within the benchmark limits.

### Currently working on

| | Track | Content | Status |
| :---: | :--- | :--- | :---: |
| 🐍 | [**Python Module 00**](./Python%20Module%2000) | Variables, functions, loops and recursion, garden-themed (`ex0`–`ex7`) | 🚧 In progress |
| 🌱 | [**Python Module 01**](./Python%20Module%2001) | Classes, object creation, encapsulation and plant types (`ex0`–`ex5`) | 🚧 In progress |

<br>

## ✦ Journey

```mermaid
flowchart LR
    A(["📚 libft<br/>Nov 17, 2026"]) --> B(["🖨️ ft_printf<br/>Dec 3, 2026"])
    B --> C(["📄 get_next_line<br/>Dec 4, 2026"])
    C --> D(["🔀 push_swap ⭐<br/>Dec 15, 2026"])
    D --> E(["🎓 Exam Rank 02<br/>Dec 22, 2026"])
    E --> F(["🐍 Python modules<br/>in progress"])

    classDef done fill:#302b63,stroke:#a78bfa,stroke-width:2px,color:#fff
    classDef wip fill:#0f0c29,stroke:#38bdf8,stroke-width:2px,stroke-dasharray:5 5,color:#fff
    class A,B,C,D,E done
    class F wip
```

<br>

## ✦ Skills

<table>
  <tr>
    <td width="33%" valign="top">

**🧠 Fundamentals**
- Low-level C and memory management (`malloc`, `free`, pointers)
- Variadic functions (`stdarg`) and recursion
- File descriptors, static variables, buffered I/O
- Clean code following the **Norm**

</td>
    <td width="33%" valign="top">

**⚙️ Algorithms**
- Sorting: selection, chunk, radix
- Complexity analysis, `O(n²)` vs `O(n log n)`
- Linked lists and stack-based data structures
- Adaptive strategies based on measured disorder

</td>
    <td width="33%" valign="top">

**🔧 Tooling**
- `Makefile`s and static libraries
- Debugging with `valgrind` and `gdb`
- Python basics and scripting
- Peer evaluation and collaborative learning

</td>
  </tr>
</table>

<br>

## ✦ Usage

```bash
git clone https://github.com/meelvl/42cursus.git
cd 42cursus
```

| Project | Build | Try it |
| :--- | :--- | :--- |
| **libft** | `make -C libft` | produces `libft/libft.a` |
| **ft_printf** | `make -C ft_printf` | link the library into your program |
| **get_next_line** | nothing to build | compile `get_next_line.c` and `get_next_line_utils.c` with your program |
| **push_swap** | `make -C push_swap` | `./push_swap/push_swap 4 67 3 87 23` |
| **checker** | `make -C push_swap bonus` | see the [push_swap README](./push_swap) |
| **Python** | nothing to build | `python3 "Python Module 01/ex1/ft_garden_data.py"` |

<br>

## ✦ Author

**mbou-ani**, 42 student  
[![GitHub](https://img.shields.io/badge/GitHub-meelvl-181717?style=flat-square&logo=github)](https://github.com/meelvl)

<br>

---

<div align="center">
<sub>Built with curiosity, coffee, and a lot of segfaults. ☕</sub>
<br><br>
<img src="https://capsule-render.vercel.app/api?type=waving&color=0:24243e,50:302b63,100:0f0c29&height=100&section=footer" width="100%" alt="">
</div>
