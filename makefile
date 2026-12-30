CPP = clang++
CPPFLAGS = -std=c++26 -I/opt/cuda/include
CPPBUILD = -L/opt/cuda/lib -lcudart --offload-arch=sm_80
CPPCPU = -xc++ -L/opt/cuda/lib -lcudart
CPPGPU = -xcuda --offload-arch=sm_80
SRCCPU = $(wildcard src/**.cpp)
SRCGPU = $(wildcard src/**.cu)
OBJCPU = $(patsubst src/%.cpp,tmp/%.cpp.o,$(SRCCPU))
OBJGPU = $(patsubst src/%.cu,tmp/%.cu.o,$(SRCGPU))

all: gear

gear: $(OBJCPU) $(OBJGPU)
	$(CPP) $(CPPBUILD) -o $@ $<

tmp/%.cu.o: src/%.cu
	$(CPP) $(CPPFLAGS) $(CPPGPU) -c -o $@ $<

tmp/%.cpp.o: src/%.cpp
	$(CPP) $(CPPFLAGS) $(CPPCPU) -c -o $@ $<

clean:
	rm -rf $(OBJCPU) $(OBJGPU) gear
