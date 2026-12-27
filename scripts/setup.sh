# Carregado por scripts/rtos setup dentro de .tools.
if [[ ! -d sdk ]]; then
    git clone --branch v3.4 --depth 1 https://github.com/espressif/ESP8266_RTOS_SDK.git sdk
    [[ $(git -C sdk rev-parse HEAD) == "$sdk_commit" ]] || fail "Tag v3.4 divergente"
    git -C sdk submodule update --init --depth 1
    git -C sdk/components/coap/libcoap -c submodule.ext/tinydtls.url=https://github.com/eclipse/tinydtls.git submodule update --init --depth 1
fi
fetch() {
    if [[ ! -f $1 ]]; then
        curl -qfsSL "$2" -o "$1.part"
        mv "$1.part" "$1"
    fi
}
fetch gcc.tgz https://dl.espressif.com/dl/xtensa-lx106-elf-gcc8_4_0-esp-2020r3-linux-amd64.tar.gz
fetch py.tgz https://github.com/astral-sh/python-build-standalone/releases/download/20250818/cpython-3.11.13%2B20250818-x86_64-unknown-linux-gnu-install_only.tar.gz
fetch gperf.tgz https://ftp.gnu.org/gnu/gperf/gperf-3.1.tar.gz
sha256sum -c "$root/scripts/downloads.sha256"
[[ -d xtensa-lx106-elf ]] || tar xf gcc.tgz
[[ -d python ]] || tar xf py.tgz
if [[ ! -x bin/gperf ]]; then
    [[ -d gperf-3.1 ]] || tar xf gperf.tgz
    (cd gperf-3.1 && ./configure --prefix="$T" && make -j1 && cp src/gperf "$T/bin/")
fi
if [[ ! -d venv ]]; then
    python/bin/python3 -m venv venv
    venv/bin/python -m pip download --index-url https://pypi.org/simple --only-binary=:all: --require-hashes -d wheels -r "$lock"
    venv/bin/python -m pip install --no-index --find-links=wheels --require-hashes -r "$lock"
fi
