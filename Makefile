obj-m += hello1.o hello2.o

# Додаємо шлях до заголовків та Debug-інфо
ccflags-y := -I$(src)/inc -g

all:
	make -C ~/repos/linux-stable M=$(PWD) modules

clean:
	make -C ~/repos/linux-stable M=$(PWD) clean
