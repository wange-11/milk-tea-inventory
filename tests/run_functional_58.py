"""12/18 功能测试：逐条驱动真实可执行文件，保存 stdout 与判定证据。

每条用例使用独立工作目录与初始数据，输入通过 stdin 管道送入；
断言只检查可观察输出和实际文件结果，不修改被测源码。
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent
WORK = Path(os.environ.get("TEMP", str(REPO))) / "milk_tea_qa_1218" / "cases"
DEFAULT_EXE = Path(os.environ.get("TEMP", str(REPO))) / "milk_tea_qa_1218" / "milk_tea.exe"
BASE = (REPO / "data" / "products.txt").read_text(encoding="utf-8")
OUT_JSON = REPO / "docs" / "test_logs" / "functional_results.json"


def fixture(text: str) -> str:
    return text


CASES: list[dict] = []


def add(cid: int, title: str, fixture_name: str, fixture_text: str | None, inputs: list[str],
        includes: list[str], excludes: list[str] | None = None, *, timeout: float = 8.0,
        post: str | None = None, note: str = "") -> None:
    CASES.append({
        "id": cid, "title": title, "fixture_name": fixture_name,
        "fixture_text": fixture_text, "inputs": inputs, "includes": includes,
        "excludes": excludes or [], "timeout": timeout, "post": post, "note": note,
    })


BASE_IN = "data/products.txt"

add(1, "正常加载 4 条样例", "data/products.txt", None, [BASE_IN, "0"],
    ["已加载 4 种商品", "请选择功能（0-9）：", "感谢使用，再见！"], ["格式有误", "重复"])

add(2, "空行跳过", "data/case02.txt",
    "1 珍珠奶茶 12.5 50\n\n2 柠檬水 8.0 3\n\n\n3 美式咖啡 15.0 20\n4 芋圆奶茶 14.0 0\n",
    ["data/case02.txt", "0"], ["已加载 4 种商品"], ["格式有误", "重复"])

add(3, "# 注释行跳过", "data/case03.txt",
    "# 开头注释一\n# 开头注释二\n1 珍珠奶茶 12.5 50\n# 中间注释\n2 柠檬水 8.0 3\n3 美式咖啡 15.0 20\n4 芋圆奶茶 14.0 0\n",
    ["data/case03.txt", "0"], ["已加载 4 种商品"], ["格式有误", "重复"])

add(4, "字段数少于 4", "tests/case04.txt",
    "1 珍珠奶茶 12.5 50\n2 柠檬水 8.0\n3 美式咖啡 15.0 20\n",
    ["tests/case04.txt", "0"], ["第 2 行格式有误，已跳过", "已加载 2 种商品"])

add(5, "字段数多于 4", "tests/case05.txt",
    "1 珍珠奶茶 12.5 50\n3 美式咖啡 15.0 20 99\n4 芋圆奶茶 14.0 0\n",
    ["tests/case05.txt", "0"], ["第 2 行格式有误，已跳过", "已加载 2 种商品"])

add(6, "编号小于等于 0", "tests/case06.txt",
    "0 零编号 5.0 10\n-1 负编号 5.0 10\n1 珍珠奶茶 12.5 50\n",
    ["tests/case06.txt", "0"], ["第 1 行格式有误，已跳过", "第 2 行格式有误，已跳过", "已加载 1 种商品"])

add(7, "单价为负", "tests/case07.txt",
    "1 珍珠奶茶 12.5 50\n2 负价奶茶 -2.0 10\n3 美式咖啡 15.0 20\n",
    ["tests/case07.txt", "0"], ["第 2 行格式有误，已跳过", "已加载 2 种商品"])

add(8, "库存为负", "tests/case08.txt",
    "1 珍珠奶茶 12.5 50\n2 负库存奶茶 8.0 -3\n3 美式咖啡 15.0 20\n",
    ["tests/case08.txt", "0"], ["第 2 行格式有误，已跳过", "已加载 2 种商品"])

add(9, "单价非数字", "tests/case09.txt",
    "1 珍珠奶茶 12.5 50\n2 非数字价格 abc 10\n3 美式咖啡 15.0 20\n",
    ["tests/case09.txt", "0"], ["第 2 行格式有误，已跳过", "已加载 2 种商品"])

add(10, "编号重复", "tests/case10.txt",
    "1 珍珠奶茶 12.5 50\n1 重复编号 9.0 9\n2 柠檬水 8.0 3\n",
    ["tests/case10.txt", "0"], ["第 2 行编号 1 重复，已跳过", "已加载 2 种商品"])

add(11, "名称超 20 字符", "tests/case11.txt",
    "1 珍珠奶茶 12.5 50\n8 " + "超" * 21 + " 8.0 8\n",
    ["tests/case11.txt", "0"], ["第 2 行格式有误，已跳过", "已加载 1 种商品"],
    note="超长名称按 UTF-8 字符数构造为 21 个汉字。")

add(12, "文件不存在", "data/missing.txt", None,
    ["data/missing.txt", "0"], ["文件 data/missing.txt 打不开，从空表开始", "感谢使用，再见！"],
    ["格式有误", "重复"])

add(13, "按编号命中", "data/products.txt", None,
    [BASE_IN, "1", "1", "1", "", "0", "", "0"],
    ["查询成功，商品编号 1", "珍珠奶茶", "12.50", "50"])

add(14, "按编号未命中", "data/products.txt", None,
    [BASE_IN, "1", "1", "99", "", "0", "", "0"],
    ["未找到编号为 99 的商品"])

add(15, "名称模糊命中多条", "data/products.txt", None,
    [BASE_IN, "1", "2", "奶茶", "", "0", "", "0"],
    ["珍珠奶茶", "芋圆奶茶", "共找到 2 条名称包含「奶茶」的商品"])

add(16, "名称模糊无命中", "data/products.txt", None,
    [BASE_IN, "1", "2", "可乐", "", "0", "", "0"],
    ["未找到名称包含「可乐」的商品"])

add(17, "库存区间命中", "data/products.txt", None,
    [BASE_IN, "1", "3", "0", "3", "", "0", "", "0"],
    ["柠檬水", "芋圆奶茶", "共找到 2 条库存在 [0, 3] 内的商品"])

add(18, "库存区间无命中", "data/products.txt", None,
    [BASE_IN, "1", "3", "100", "200", "", "0", "", "0"],
    ["未找到库存在 [100, 200] 内的商品"])

add(19, "区间下限大于上限", "data/products.txt", None,
    [BASE_IN, "1", "3", "5", "3", "6", "", "0", "", "0"],
    ["【失败】输入无效，请输入 5 到 ", "未找到库存在 [5, 6] 内的商品"],
    note="下限 5；上限先输入 3 被拒绝，按提示改输 6 后继续。")

add(20, "显示全部", "data/products.txt", None,
    [BASE_IN, "1", "4", "", "0", "", "0"],
    ["珍珠奶茶", "柠檬水", "美式咖啡", "芋圆奶茶", "共 4 条商品记录"])

add(21, "空表显示全部", "data/empty.txt", "", [ "data/empty.txt", "1", "4", "", "0", "", "0"],
    ["已加载 0 种商品", "当前没有任何商品记录，请先增加商品"])

add(22, "查询子菜单返回", "data/products.txt", None,
    [BASE_IN, "1", "0", "", "0"], ["-------- 查询商品 --------", "请选择功能（0-9）：", "感谢使用，再见！"],
    ["查询成功", "未找到"])

add(23, "正常增加（尾插）", "data/products.txt", None,
    [BASE_IN, "2", "5", "红豆奶茶", "13.0", "2", "", "1", "4", "", "0", "", "0", "n"],
    ["已增加商品「红豆奶茶」（编号 5）", "共 5 条商品记录"],
    post="added_tail")

add(24, "重复编号", "data/products.txt", None,
    [BASE_IN, "2", "1", "", "0"], ["编号 1 已存在，增加失败"],
    post="unchanged_data")

add(25, "名称含空格", "data/products.txt", None,
    [BASE_IN, "2", "5", "红豆 奶茶", "红豆奶茶", "13.0", "2", "", "0", "n"],
    ["名称需非空、不含空格、不超过 20 个字符", "已增加商品「红豆奶茶」（编号 5）"],
    note="先输入含空格名称触发拒绝，再按提示重输合法名称。")

add(26, "名称为空", "data/products.txt", None,
    [BASE_IN, "2", "5", "", "红豆奶茶", "13.0", "2", "", "0", "n"],
    ["名称需非空、不含空格、不超过 20 个字符", "已增加商品「红豆奶茶」（编号 5）"],
    note="名称直接回车被拒绝，再按提示重输合法名称。")

add(27, "增加时单价为负", "data/products.txt", None,
    [BASE_IN, "2", "5", "红豆奶茶", "-1", "13.0", "2", "", "0", "n"],
    ["输入无效，请输入 0 到", "已增加商品「红豆奶茶」（编号 5）"])

add(28, "增加时库存为负", "data/products.txt", None,
    [BASE_IN, "2", "5", "红豆奶茶", "13.0", "-1", "2", "", "0", "n"],
    ["输入无效，请输入 0 到", "已增加商品「红豆奶茶」（编号 5）"])

add(29, "删除存在编号并确认 y", "data/products.txt", None,
    [BASE_IN, "3", "1", "y", "", "0", "n"],
    ["即将删除的商品：", "已删除商品「珍珠奶茶」（编号 1）"])

add(30, "删除确认 n", "data/products.txt", None,
    [BASE_IN, "3", "2", "n", "", "0"],
    ["即将删除的商品：", "已取消删除，商品未改动"], ["已删除商品"])

add(31, "删除不存在编号", "data/products.txt", None,
    [BASE_IN, "3", "99", "", "0"], ["未找到编号为 99 的商品，无法删除"])

add(32, "删除首结点", "data/products.txt", None,
    [BASE_IN, "3", "1", "y", "", "1", "4", "", "0", "", "0", "n"],
    ["已删除商品「珍珠奶茶」（编号 1）", "共 3 条商品记录"], post="deleted_head")

add(33, "删除尾结点", "data/products.txt", None,
    [BASE_IN, "3", "4", "y", "", "1", "4", "", "0", "", "0", "n"],
    ["已删除商品「芋圆奶茶」（编号 4）", "共 3 条商品记录"], post="deleted_tail")

add(34, "空表删除", "data/empty.txt", "", ["data/empty.txt", "3", "1", "", "0"],
    ["已加载 0 种商品", "未找到编号为 1 的商品，无法删除"])

add(35, "修改名称", "data/products.txt", None,
    [BASE_IN, "4", "1", "1", "黑糖珍珠", "0", "", "0", "n"],
    ["商品名已改为「黑糖珍珠」", "修改结束，编号 1 的商品信息已更新", "黑糖珍珠"])

add(36, "修改单价", "data/products.txt", None,
    [BASE_IN, "4", "1", "2", "9.9", "0", "", "0", "n"],
    ["单价已改为 9.90", "修改结束，编号 1 的商品信息已更新"])

add(37, "修改库存", "data/products.txt", None,
    [BASE_IN, "4", "1", "3", "7", "0", "", "0", "n"],
    ["库存已改为 7", "修改结束，编号 1 的商品信息已更新"])

add(38, "连续改多项", "data/products.txt", None,
    [BASE_IN, "4", "1", "1", "招牌珍珠奶茶", "2", "13.5", "3", "66", "0", "", "1", "4", "", "0", "", "0", "n"],
    ["商品名已改为「招牌珍珠奶茶」", "单价已改为 13.50", "库存已改为 66", "招牌珍珠奶茶", "共 4 条商品记录"],
    post="updated_all")

add(39, "修改不存在编号", "data/products.txt", None,
    [BASE_IN, "4", "99", "", "0"], ["未找到编号为 99 的商品，无法修改"])

add(40, "编号不可改", "data/products.txt", None,
    [BASE_IN, "4", "1", "0", "", "0"],
    ["当前商品信息（编号不可修改）：", "1 商品名  2 单价  3 库存  0 结束修改", "修改结束，编号 1 的商品信息已更新"],
    note="查看修改子菜单：仅名称、单价、库存与结束，无修改编号入口。")

SORT_IDS = "3 美式咖啡 15.0 20\n1 珍珠奶茶 12.5 50\n4 芋圆奶茶 14.0 0\n2 柠檬水 8.0 3\n"
add(41, "按编号升序", "data/sort_ids.txt", SORT_IDS,
    ["data/sort_ids.txt", "5", "1", "1", "", "0", "n"],
    ["排序完成"], post="order:1,2,3,4")
add(42, "按编号降序", "data/sort_ids.txt", SORT_IDS,
    ["data/sort_ids.txt", "5", "1", "2", "", "0", "n"],
    ["排序完成"], post="order:4,3,2,1")
add(43, "按名称升序", "data/products.txt", None,
    [BASE_IN, "5", "2", "1", "", "0", "n"],
    ["排序完成"], post="order:2,1,3,4")
add(44, "按单价降序", "data/products.txt", None,
    [BASE_IN, "5", "3", "2", "", "0", "n"],
    ["排序完成"], post="order:3,4,1,2")
add(45, "按库存升序", "data/products.txt", None,
    [BASE_IN, "5", "4", "1", "", "0", "n"],
    ["排序完成"], post="order:4,2,3,1")
add(46, "单元素排序", "data/one.txt", "1 珍珠奶茶 12.5 50\n",
    ["data/one.txt", "5", "1", "2", "", "0", "n"],
    ["排序完成"], post="order:1")
add(47, "空表排序", "data/empty.txt", "", ["data/empty.txt", "5", "", "0"],
    ["当前没有商品，无法排序"])

add(48, "排序不交换数据域", "", None, [], [])

add(49, "统计 4 样例", "data/products.txt", None,
    [BASE_IN, "6", "", "0"],
    ["商品种类数：4", "库存总件数：73", "库存总价值：949.00", "平均单价  ：12.38", "缺货商品数：1", "统计完成"])
add(50, "极值商品", "data/products.txt", None,
    [BASE_IN, "6", "", "0"],
    ["单价最高  ：美式咖啡（15.00）", "单价最低  ：柠檬水（8.00）", "库存最多  ：珍珠奶茶（50）", "库存最少  ：芋圆奶茶（0）"])
add(51, "空表统计", "data/empty.txt", "", ["data/empty.txt", "6", "", "0"],
    ["暂无商品，无法统计"])
add(52, "低库存预警", "data/products.txt", None,
    [BASE_IN, "7", "", "0"],
    ["柠檬水", "芋圆奶茶", "共 2 种低库存商品"])
add(53, "无低库存", "data/no_low.txt", "1 珍珠奶茶 12.5 5\n2 美式咖啡 15.0 10\n",
    ["data/no_low.txt", "7", "", "0"], ["暂无低库存商品"])
add(54, "保存", "data/case54.txt", None, ["data/case54.txt", "8", "", "0"],
    ["已保存到 data/case54.txt"], post="saved_exact")
add(55, "重载", "data/case55.txt", None, ["data/case55.txt", "9", "", "0"],
    ["已重新加载 data/case55.txt，原文件备份为 .bak"], post="backup_exact")
add(56, "退出有未保存", "data/products.txt", None,
    [BASE_IN, "2", "5", "红豆奶茶", "13.0", "2", "", "0", "n"],
    ["有未保存的修改，是否保存到文件？", "感谢使用，再见！"], post="unchanged_data")
add(57, "退出无未保存", "data/products.txt", None, [BASE_IN, "0"],
    ["感谢使用，再见！"], ["有未保存的修改"])
add(58, "输入流 EOF", "data/products.txt", None, [BASE_IN],
    ["请选择功能（0-9）："], ["有未保存的修改", "按回车键继续"], timeout=3.0, post="exit_clean")


def normalize(text: str) -> str:
    return text.replace("\r\n", "\n").replace("\r", "\n")


def extract_order(stdout: str) -> list[int]:
    """从输出中提取最后一次呈现商品表的编号顺序（仅用于可读的附加证据）。"""
    lines = normalize(stdout).splitlines()
    ids: list[int] = []
    current: list[int] = []
    for line in lines:
        stripped = line.rstrip()
        fields = stripped.split()
        if len(fields) == 4 and fields[0].isdigit() and fields[3].isdigit():
            try:
                float(fields[2])
            except ValueError:
                continue
            current.append(int(fields[0]))
        else:
            if len(current) > len(ids):
                ids = current
            current = []
    if len(current) > len(ids):
        ids = current
    return ids


def run() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", type=Path, default=DEFAULT_EXE)
    ap.add_argument("--out", type=Path, default=OUT_JSON)
    ap.add_argument("--only", default="")
    args = ap.parse_args()
    if not args.exe.exists():
        raise SystemExit(f"executable not found: {args.exe}")
    if WORK.exists():
        shutil.rmtree(WORK)
    WORK.mkdir(parents=True)
    selected = {int(x) for x in args.only.split(",") if x} if args.only else None

    results: list[dict] = []
    for spec in CASES:
        cid = spec["id"]
        if selected is not None and cid not in selected:
            continue
        if cid == 48:
            results.append({**{k: v for k, v in spec.items() if k != "fixture_text"}, "special": "review_only"})
            continue
        case_dir = WORK / f"case_{cid:02d}"
        (case_dir / "data").mkdir(parents=True)
        (case_dir / "tests").mkdir(parents=True)
        baseline_bytes = (REPO / "data" / "products.txt").read_bytes()
        (case_dir / "data" / "products.txt").write_bytes(baseline_bytes)
        fixture_name = spec["fixture_name"]
        fixture_text = spec["fixture_text"]
        before_data = baseline_bytes
        if fixture_name in ("data/case54.txt", "data/case55.txt") and fixture_text is None:
            # 例 54/55 使用改名后的样例副本：内容与基线相同，文件名用于明确展示保存/重载路径。
            target = case_dir / fixture_name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(baseline_bytes)
            before_data = baseline_bytes
        elif fixture_text is not None and fixture_name != "data/products.txt":
            raw = fixture_text.encode("utf-8")
            target = case_dir / fixture_name
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_bytes(raw)
            before_data = raw
        elif fixture_name not in ("data/empty.txt",) and fixture_name.endswith(".txt") and fixture_text is not None:
            raw = fixture_text.encode("utf-8")
            target = case_dir / fixture_name
            target.write_bytes(raw)
            before_data = raw
        if fixture_name == "data/empty.txt" and fixture_text == "":
            target = case_dir / fixture_name
            target.write_bytes(b"")
            before_data = b""
        payload = ("\n".join(spec["inputs"]) + "\n").encode("utf-8")
        t0 = time.perf_counter()
        timed_out = False
        try:
            proc = subprocess.run([str(args.exe)], input=payload, cwd=str(case_dir),
                                  stdout=subprocess.PIPE, stderr=subprocess.PIPE,
                                  timeout=spec["timeout"])
            rc, out_b, err_b = proc.returncode, proc.stdout, proc.stderr
        except subprocess.TimeoutExpired as exc:
            timed_out = True
            rc, out_b, err_b = -999, exc.stdout or b"", exc.stderr or b""
        elapsed = round(time.perf_counter() - t0, 3)
        out = normalize(out_b.decode("utf-8", "replace"))
        err = normalize(err_b.decode("utf-8", "replace"))
        checks: list[dict] = []
        for token in spec["includes"]:
            checks.append({"kind": "include", "value": token, "ok": token in out})
        for token in spec["excludes"]:
            checks.append({"kind": "exclude", "value": token, "ok": token not in out})
        checks.append({"kind": "exit0", "ok": (rc == 0 and not timed_out)})
        checks.append({"kind": "stderr_empty", "ok": err == ""})
        post_ok = True
        post_evidence: dict = {}
        post = spec["post"]
        if post:
            if post.startswith("order:"):
                want = [int(x) for x in post.split(":", 1)[1].split(",")]
                got = extract_order(out)
                post_evidence = {"expected_order": want, "observed_order": got}
                post_ok = got == want
            elif post == "added_tail":
                got = extract_order(out)
                post_evidence = {"observed_order": got}
                post_ok = got == [1, 2, 3, 4, 5]
            elif post in ("unchanged_data", "saved_exact"):
                after = (case_dir / fixture_name).read_bytes()
                if post == "unchanged_data":
                    post_evidence = {"sha256": hashlib.sha256(after).hexdigest(),
                                     "unchanged": after == before_data}
                    post_ok = after == before_data
                else:
                    # Windows 文本流将 '\n' 写为 CRLF；这里校验落盘字节，保留真实换行形式。
                    expected = ("1 珍珠奶茶 12.50 50\r\n2 柠檬水 8.00 3\r\n3 美式咖啡 15.00 20\r\n"
                                "4 芋圆奶茶 14.00 0\r\n").encode("utf-8")
                    post_evidence = {"saved_text": after.decode("utf-8", "replace"),
                                     "exact_overwrite": after == expected}
                    post_ok = after == expected
            elif post in ("deleted_head", "deleted_tail"):
                # 场景没有保存，所以内存中的顺序来自查询全部的最后一张表。
                got = extract_order(out)
                expected = [2, 3, 4] if post == "deleted_head" else [1, 2, 3]
                post_evidence = {"observed_order": got, "expected_order": expected}
                post_ok = got == expected
            elif post == "updated_all":
                got = extract_order(out)
                lines = [ln.strip() for ln in normalize(out).splitlines()]
                found = next((ln for ln in lines if ln.startswith("1 ") and "招牌珍珠奶茶" in ln and "13.50" in ln and ln.rstrip().endswith("66")), None)
                post_evidence = {"observed_order": got, "updated_row": found}
                post_ok = got == [1, 2, 3, 4] and found is not None
            elif post == "backup_exact":
                bak = (case_dir / (fixture_name + ".bak")).read_bytes()
                post_evidence = {"backup_exists": True, "backup_equals_original": bak == before_data,
                                 "backup_sha256": hashlib.sha256(bak).hexdigest()}
                post_ok = bak == before_data
            elif post == "exit_clean":
                post_evidence = {"exit_code": rc, "timed_out": timed_out, "elapsed_seconds": elapsed}
                post_ok = rc == 0 and not timed_out
            checks.append({"kind": "post:" + post, "ok": post_ok})
        ok = all(c["ok"] for c in checks) and post_ok
        results.append({
            "id": cid, "title": spec["title"], "fixture": fixture_name, "inputs": spec["inputs"],
            "stdout": out, "stderr": err, "exit_code": rc, "timed_out": timed_out,
            "elapsed_seconds": elapsed, "checks": checks, "post_evidence": post_evidence,
            "passed": ok, "note": spec["note"],
        })
        failed = [c for c in checks if not c["ok"]]
        print(f"{cid:02d} {'PASS' if ok else 'FAIL'} {spec['title']}  ({len(out.splitlines())} lines, {elapsed}s)"
              + (f" failed={failed}" if failed else ""))
        if not ok:
            print("  last stdout lines:", repr("\n".join(out.splitlines()[-12:])))
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(json.dumps(results, ensure_ascii=False, indent=2), encoding="utf-8")
    skipped = [r["id"] for r in results if r.get("special") == "review_only"]
    executed = [r for r in results if r.get("special") != "review_only"]
    passed = sum(1 for r in executed if r.get("passed"))
    print(f"TOTAL executed={len(executed)} passed={passed} skipped_review={skipped}; results={args.out}")
    return 0 if passed == len(executed) and len(executed) == 57 else 1


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    raise SystemExit(run())
