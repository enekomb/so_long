# For computers without a Linux desktop: compiles the game and shows its window in the browser.
FROM debian:bookworm

RUN apt-get update \
    && apt-get install -y --no-install-recommends \
        build-essential libbsd-dev libx11-dev libxext-dev zlib1g-dev \
        novnc tigervnc-standalone-server websockify \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /so_long
COPY . .
RUN make && useradd --create-home player
COPY docker/index.html /usr/share/novnc/index.html

USER player
CMD ["bash", "docker/start.sh"]
