cd ${SPE_FREERTOS_BSP}/rt-aux-qc
cp out/t23x/spe.bin ${LINUX_FOR_TEGRA}/bootloader/spe_t234.bin

cd ${LINUX_FOR_TEGRA}
sudo ./flash.sh -k A_spe-fw jetson-orin-nano-devkit-super internal

cd ${SPE_FREERTOS_BSP}/rt-aux-qc