ARG BASE_IMAGE=lilian1024/opencv:4.x
ARG ENABLE_ADDITIONAL_GCC=false
ARG BUILD_TYPE=DEBUG

FROM ${BASE_IMAGE}

#Prepare and build sentinelle
WORKDIR /app/sentinelle-src

RUN ["apt", "update"]
RUN ["apt", "upgrade", "-y"]

RUN ["apt", "install", "-y", "gdb", "libjsoncpp-dev", "libyaml-cpp-dev", "libmosquitto-dev"]

ARG ENABLE_ADDITIONAL_GCC

#Install correct version of g++ for ubuntu 24.x
RUN if $ENABLE_ADDITIONAL_GCC; then apt install -y software-properties-common gcc-14 g++-14; fi
RUN if $ENABLE_ADDITIONAL_GCC; then add-apt-repository -y ppa:ubuntu-toolchain-r/test; fi
RUN if $ENABLE_ADDITIONAL_GCC; then update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-14 100; fi
RUN if $ENABLE_ADDITIONAL_GCC; then update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-14 100; fi

COPY ./src ./src
COPY ./CMakeLists.txt ./CMakeLists.txt

RUN ["mkdir", "build"]

WORKDIR /app/sentinelle-src

ARG BUILD_TYPE

RUN cmake -D CMAKE_BUILD_TYPE=$BUILD_TYPE -B build
RUN ["cmake", "--build", "build", "-j", "18"]

WORKDIR /app/sentinelle

RUN ["cp", "/app/sentinelle-src/build/Sentinelle", "./"]
RUN ["rm", "-r", "/app/sentinelle-src"]

#Setup and run app
RUN ["mkdir", "/data"]

COPY ./example/config.yml /data/config.yml

ENV SENTINELLE_SETTINGS_FILE=/data/config.yml

VOLUME [ "/data" ]

ENTRYPOINT [ "/app/sentinelle/Sentinelle" ]
