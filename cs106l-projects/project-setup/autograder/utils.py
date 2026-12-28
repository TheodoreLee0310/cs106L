_AUTOGRADER_PACKAGES = [
    # 用于日志和彩色输出
    "colorama==0.4.6"
]

# ==============================================================================
# 虚拟环境设置
# ==============================================================================


def _check_virtualenv():
    import sys
    import os
    import subprocess

    venv_path = os.path.dirname(os.path.abspath(__file__))

    # 第一个条件检查当前是否运行在**正确的**虚拟环境中。
    # 第二个条件检查是否已通过本脚本正确设置了环境变量。
    if os.environ.get("VIRTUAL_ENV", None) != venv_path or "VIRTUAL_ENV_BIN" not in os.environ:
        config_path = os.path.join(venv_path, "pyvenv.cfg")
        if not os.path.isfile(config_path):
            print("🔍 Virtual environment not found. Creating one in 'autograder/'...")
            subprocess.check_call([sys.executable, "-m", "venv", venv_path])
            print("✅ Virtual environment created.")

        bin_dir = next((bd for bd in ["Scripts", "bin"] if os.path.isdir(os.path.join(venv_path, bd))), None)
        if bin_dir is None:
            raise RuntimeError("Couldn't find 'Scripts' or 'bin' directory in virtual environment")
        bin_dir = os.path.join(venv_path, bin_dir)

        env = os.environ.copy()
        env["PATH"] = os.pathsep.join([bin_dir, *env.get("PATH", "").split(os.pathsep)])
        env["VIRTUAL_ENV"] = venv_path  # 虚拟环境根目录就在 bin 目录的上一级
        env["VIRTUAL_ENV_BIN"] = bin_dir
        env["VIRTUAL_ENV_PROMPT"] = os.path.basename(venv_path)

        # 修复 Windows 上的编码错误（尤其是使用 pip 安装包时）
        env["PYTHONIOENCODING"] = "utf-8"

        interpreter_path = os.path.join(bin_dir, "python")
        result = subprocess.run([interpreter_path] + sys.argv, env=env)
        sys.exit(result.returncode)


_check_virtualenv()


# ==============================================================================
# Pip 依赖包安装
# ==============================================================================

def _install_requirement(package: str):
    import subprocess
    import sys

    subprocess.check_call(
        [sys.executable, "-m", "pip", "install", package],
        stdout=subprocess.DEVNULL,
    )

def _install_requirements():
    import sys
    import subprocess
    import os

    print("⏳ Installing autograder packages (this may take a few minutes)...")

    # 可能需要先更新 pip 才能安装依赖包，因此这里做一下检查
    def check_pip_update():
        # 确保已安装 pip
        subprocess.check_call([sys.executable, "-m", "ensurepip", "--default-pip"], stdout=subprocess.DEVNULL)
        result = subprocess.run(
            [sys.executable, "-m", "pip", "list", "--outdated"],
            stdout=subprocess.PIPE,
            stderr=subprocess.DEVNULL,
            text=True,
        )
        return "pip" in result.stdout

    if check_pip_update():
        subprocess.check_call(
            [sys.executable, "-m", "pip", "install", "-U", "pip"],
            stdout=subprocess.DEVNULL,
        )

    REQUIREMENTS = os.path.join(os.path.dirname(__file__), "requirements.txt")

    # 自动评分器核心所需的依赖包
    for package in _AUTOGRADER_PACKAGES:
        _install_requirement(package)

    # 作业特定的依赖包
    if os.path.isfile(REQUIREMENTS):
        subprocess.check_call(
            [sys.executable, "-m", "pip", "install", "-r", REQUIREMENTS],
            stdout=subprocess.DEVNULL,
        )

    print("✅ Autograder packages installed.")


# 在导入时自动安装评分器依赖包
_install_requirements()

# ==============================================================================
# 导入模块
# ==============================================================================

import os
from dataclasses import dataclass
from typing import Callable, List, Optional, Union
from colorama import Fore, init, Style, Back

init()


# ==============================================================================
# 检查更新
# ==============================================================================


def check_for_updates():
    import subprocess

    def needs_update() -> bool:
        try:
            subprocess.check_call(
                ["git", "rev-parse", "--is-inside-work-tree"],
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
            )
            subprocess.check_call(
                ["git", "fetch", "origin"],
                stdout=subprocess.DEVNULL,
                stderr=subprocess.DEVNULL,
            )

            origin_main_commit = subprocess.check_output(
                ["git", "rev-parse", "origin/main"]
            ).strip()
            result = subprocess.run(
                ["git", "merge-base", "--is-ancestor", origin_main_commit, "HEAD"]
            )
            return result.returncode != 0

        except subprocess.CalledProcessError:
            return False

    if needs_update():
        tab = f"{Back.YELLOW} {Back.RESET} "
        print(
            f"\n{tab}It looks like your assignment might be out of date. Try running:"
            f"\n{tab}\n{tab}\tgit pull origin main"
            f"\n{tab}\n{tab}to fetch any updates, and then re-run your code.\n"
        )


check_for_updates()


# ==============================================================================
# 自动评分器核心
# ==============================================================================

ASSIGNMENT_DIR = os.path.abspath(os.path.join(os.path.dirname(__file__), os.pardir))
AUTOGRADER_DIR = os.path.join(ASSIGNMENT_DIR, "autograder")

TestFunction = Callable[[], Union[bool, None]]
"""
测试函数不接受任何参数。
测试通过时返回 True 或 None，测试失败时返回 False。
也可以通过抛出异常来表示失败，异常详情将打印到控制台。
"""

@dataclass(frozen=True)
class TestPart:
    name: str
    func: TestFunction
    special: bool = False


class Autograder:
    parts: List[TestPart] = []
    setup: Optional[TestFunction] = None
    teardown: Optional[TestFunction] = None

    def add_part(self, name: str, func: Callable[[], bool]) -> None:
        self.parts.append(TestPart(name, func))

    def run(self) -> None:
        parts = self.parts.copy()
        if self.setup:
            parts.insert(0, TestPart("Autograder Setup", self.setup, True))
        if self.teardown:
            parts.append(TestPart("Autograder Teardown", self.teardown, True))

        failures = False
        for part in parts:
            header = f"Running test: {part.name}... 🧪".ljust(80)
            print(f"\n{Back.CYAN}{Fore.LIGHTWHITE_EX}{header}{Style.RESET_ALL}")

            result = None
            error = None

            try:
                result = part.func()
            except Exception as e:
                error = e
                result = False

            if result is None or result:
                if not part.special:
                    print(f"{Fore.GREEN}✅ {part.name} passed! 🚀 {Fore.RESET}")
            else:
                print(f"{Fore.RED}❌ {part.name} failed! 😞 {Fore.RESET}")
                if error:
                    print(f"{Style.BRIGHT}Reason:{Style.DIM} {error}{Style.RESET_ALL}")
                failures = True

                if part.special:
                    break

        if not failures:
            message = "🚀🚀🚀 Congratulations, your code passed all the autograder tests! 🚀🚀🚀"
            message = message.ljust(75)
            print(
                f"\n{Back.LIGHTGREEN_EX}{Fore.LIGHTWHITE_EX}{message}{Style.RESET_ALL}"
            )


# ==============================================================================
# CastXML 安装
# ==============================================================================

_castxml_installed: bool = False

def install_castxml():
    global _castxml_installed
    _castxml_installed = True

    castxml_install_packages = [
        # 用于安装 CastXML
        "requests==2.32.3",
        # 用于安装 CastXML
        "py-cpuinfo==9.0.0",
        # 用于在代码中检查 C++ 文件。3.x 是首个支持读取 CastXML v2026.01.30
        # 输出的版本（2.x 无法重新链接其类）。
        "pygccxml==3.0.2"
    ]

    for package in castxml_install_packages:
        _install_requirement(package)

    bin_path = os.environ.get("VIRTUAL_ENV_BIN")
    castxml_dir = os.path.join(bin_path, "castxml")

    castxml_bin_dir = os.path.join(castxml_dir, "bin")
    os.environ["PATH"] = os.pathsep.join(
        [castxml_bin_dir, *os.environ.get("PATH", "").split(os.pathsep)]
    )

    def get_macos_major():
        import platform
        import subprocess

        version = platform.mac_ver()[0]
        # 使用旧版 SDK 构建的 Python 会将 macOS 11 及之后的每个版本都报告为
        # "10.16"，因此在这种情况下直接向系统查询版本号。
        if not version or version.startswith("10.16"):
            try:
                version = subprocess.run(
                    ["sw_vers", "-productVersion"],
                    capture_output=True,
                    text=True,
                    env={**os.environ, "SYSTEM_VERSION_COMPAT": "0"},
                ).stdout.strip()
            except OSError:
                pass
        try:
            return int(version.split(".")[0])
        except ValueError:
            return 0

    def get_platform_file():
        """获取当前机器需要下载的 CastXMLSuperbuild 发行版本和压缩包名称。"""
        import platform
        import cpuinfo
        import re

        os_name = platform.system().lower()
        arch = platform.machine().lower()

        # CastXML 使用自身捆绑的 Clang 进行解析，因此该 Clang 必须能够理解
        # 学生的标准库头文件。v0.6.5 自带的版本对当前环境来说太旧了：Xcode 16.3+
        # 命令行工具中的 libc++ 会调用 __builtin_ctzg，而 GCC 15 的 libstdc++
        # 使用了 bf16 字面量和 __assume__，导致解析任何包含 <string> 的文件都会失败。
        # v2026.01.30 捆绑了 LLVM 21。Alma Linux 8 是其通用性最好的 Linux 构建版
        # （glibc 2.28）。
        if os_name == "linux" and arch == "aarch64":
            return "v2026.01.30", "castxml-alma-linux-8-arm-aarch64.tar.gz"
        elif os_name == "linux":
            return "v2026.01.30", "castxml-alma-linux-8-x86_64.tar.gz"
        elif os_name == "darwin":
            # 需要处理在 Apple Silicon 上通过 Rosetta 运行 Python 的情况
            brand = cpuinfo.get_cpu_info()["brand_raw"]
            is_arm = "arm" in arch or re.match(r"Apple M\d+", brand)
            # v2026.01.30 的 macOS 二进制文件需要 macOS 15。旧款 Mac 无论如何也
            # 无法安装带新头文件的命令行工具，因此继续使用 v0.6.5，足以解析它们
            # 现有的头文件。
            if get_macos_major() >= 15:
                if is_arm:
                    return "v2026.01.30", "castxml-macos-15-arm64.tar.gz"
                return "v2026.01.30", "castxml-macos-15-intel-x86_64.tar.gz"
            if is_arm:
                return "v0.6.5", "castxml-macos-arm.tar.gz"
            return "v0.6.5", "castxml-macosx.tar.gz"
        elif os_name == "windows":
            # win11 构建版与 v0.6.5 一样链接 MSVC 运行时。而 windows-2022 版本
            # 链接的是 MinGW 的 libstdc++-6.dll，当 PATH 前面存在旧版副本（如 Git
            # for Windows 自带的副本）时会发生崩溃。
            return "v2026.01.30", "castxml-windows-win11-amd64.zip"

        raise RuntimeError(
            f"It looks like you are running on an unknown platform: {os_name}/{arch}. Please make a post on EdStem!"
        )

    castxml_release, castxml_file = get_platform_file()
    castxml_download_url = f"https://github.com/CastXML/CastXMLSuperbuild/releases/download/{castxml_release}/{castxml_file}"

    # 记录 castxml_dir 中解压的是哪个下载版本，以便需要不同构建版的机器
    # 能重新获取，而不是保留旧版本。在此文件出现之前安装的都是 v0.6.5。
    castxml_version_path = os.path.join(castxml_dir, "cs106l-castxml-url.txt")
    if os.path.isdir(castxml_dir):
        try:
            with open(castxml_version_path) as f:
                installed_url = f.read().strip()
        except OSError:
            installed_url = f"https://github.com/CastXML/CastXMLSuperbuild/releases/download/v0.6.5/{castxml_file}"
        if installed_url == castxml_download_url:
            return
        import shutil
        shutil.rmtree(castxml_dir)

    print("⏳ Installing CastXML...")

    import requests
    import zipfile
    import tarfile

    castxml_archive_path = os.path.join(bin_path, castxml_file)

    with requests.get(castxml_download_url, stream=True) as r:
        r.raise_for_status()
        with open(castxml_archive_path, "wb") as f:
            for chunk in r.iter_content(chunk_size=8192):
                f.write(chunk)

    if castxml_file.endswith(".zip"):
        with zipfile.ZipFile(castxml_archive_path, "r") as zip_ref:
            zip_ref.extractall(bin_path)
    elif castxml_file.endswith(".tar.gz"):
        with tarfile.open(castxml_archive_path, "r:gz") as tar_ref:
            tar_ref.extractall(bin_path)

    with open(castxml_version_path, "w") as f:
        f.write(castxml_download_url)

    print("✅ Installed CastXML!")


def get_declarations(*files: os.PathLike):
    if not _castxml_installed:
        raise RuntimeError(
            "CastXML is not installed. Please run `install_castxml()` before calling `get_declarations()`."
        )

    import subprocess
    from pygccxml import utils as gccutils
    from pygccxml import declarations
    from pygccxml import parser
    import logging

    # 阻止 pygccxml 输出 INFO 级别的日志信息
    gccutils.loggers.set_level(logging.WARNING)

    for file in files:
        abs_path = os.path.join(ASSIGNMENT_DIR, file)
        if not os.path.isfile(abs_path):
            raise FileNotFoundError(f"Couldn't find file: {abs_path}")

    # 获取 C++ 解析器
    generator_path, generator_name = gccutils.find_xml_generator()

    compiler_path = None
    if os.name == "nt":
        result = result = subprocess.run(
            ["where", "g++"], capture_output=True, text=True
        )
        if result.returncode != 0:
            raise RuntimeError(
                "Couldn't find the path to g++. Did you follow the setup instructions?\n\nhttps://github.com/cs106l/cs106l-projects/blob/main/project-setup/README.md"
            )
        compiler_path = result.stdout.strip()
        compiler_path = f'"(" "{compiler_path}" -std=c++11 ")"'

    # 配置 C++ 解析器
    xml_generator_config = parser.xml_generator_configuration_t(
        xml_generator_path=generator_path,
        xml_generator=generator_name,
        compiler="g++",
        compiler_path=compiler_path,
        working_directory=ASSIGNMENT_DIR,
        ccflags="-std=c++11",
    )

    try:
        decls: List[declarations.declaration_t] = parser.parse(files, xml_generator_config)
    except Exception as e:
        print()
        print(e)
        print()
        print(
            f"{Fore.RED}{Back.YELLOW}Failed to parse {', '.join(files)}. Did you remember to recompile your code?{Style.RESET_ALL}"
        )
        print(
            f"{Fore.LIGHTWHITE_EX}If your code is compiling correctly, please reach out on Ed with the error message above.{Fore.RESET}\n"
        )
        raise Exception("Failed to parse C++ file")
    
    return decls