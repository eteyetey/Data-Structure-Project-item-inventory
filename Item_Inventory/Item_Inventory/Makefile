
# 컴파일러 및 컴파일 옵션
CXX = g++
CXXFLAGS = -std=c++20 -Wall -Wextra -MMD -MP

# 실행파일 이름
TARGET = inventory

# 컴파일할 소스파일
SRCS = main.cpp Action.cpp Item.cpp ItemLinkedList.cpp Inventory.cpp Storage.cpp StorageManager.cpp FileManager.cpp

# cpp 파일을 o 파일로 변경
OBJS = $(SRCS:.cpp=.o)
DEPS = $(OBJS:.o=.d)

# 전체 빌드
all: $(TARGET)

# 오브젝트 파일들을 연결하여 실행파일 생성
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(TARGET)

# 각 cpp 파일 컴파일
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# 생성된 파일 삭제
clean:
	rm -f $(OBJS) $(DEPS) $(TARGET)

# 헤더파일 변경사항 확인
-include $(DEPS)

.PHONY: all clean
