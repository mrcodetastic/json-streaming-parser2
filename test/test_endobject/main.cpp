#include <Arduino.h>
#include <unity.h>

#include "JsonStreamingParser2.h"
#include "JsonHandler.h"

class FakeHandler : public JsonHandler {
  public:
    int startObjectCount = 0;
    int endObjectCount = 0;
    int startArrayCount = 0;
    int endArrayCount = 0;
    int valueCount = 0;
    bool started = false;
    bool ended = false;

    void endArray(ElementPath path) override { endArrayCount++; }
    void endDocument() override { ended = true; }
    void endObject(ElementPath path) override { endObjectCount++; }
    void startArray(ElementPath path) override { startArrayCount++; }
    void startDocument() override { started = true; }
    void startObject(ElementPath path) override { startObjectCount++; }
    void value(ElementPath path, ElementValue value) override { valueCount++; }
    void whitespace(char c) override { }
};

void test_endobject_stack_index() {
  FakeHandler handler;
  JsonStreamingParser parser;
  parser.setHandler(&handler);

  const char* json = "{\"outer\":{\"inner\":1}}";
  for (size_t i = 0; i < strlen(json); i++) {
    parser.parse(json[i]);
    if (parser.hasParseError()) break;
  }

  if (parser.hasParseError()) {
    char _msgbuf[256];
    snprintf(_msgbuf, sizeof(_msgbuf), "Parser reported an error: %s (stackDepth=%d bufferPos=%d charCount=%d)",
             parser.getErrorMessage() ? parser.getErrorMessage() : "(null)",
             parser.getStackDepth(), parser.getBufferPosition(), parser.getCharacterCount());
    TEST_FAIL_MESSAGE(_msgbuf);
  }  
  TEST_ASSERT_EQUAL_INT_MESSAGE(2, handler.endObjectCount, "Expected two endObject calls (inner and outer)");
  TEST_ASSERT_EQUAL_INT_MESSAGE(0, parser.getStackDepth(), "Expected stack depth to be zero after parsing document");
}

int main(int argc, char **argv) {
  UNITY_BEGIN();
  RUN_TEST(test_endobject_stack_index);
  return UNITY_END();
}
