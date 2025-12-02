default: build

build: clean
	gcc -g -Wall -o main main.c -l curl 

clean:
	rm -rf curl 

test: build
	./curl https://freegeoip.app/json/ 
