const test = require("node:test");
const assert = require("node:assert/strict");
const { errorText } = require("../js/api.js");

test("a plain sentence from the grill is kept", () => {
  assert.equal(errorText(409, "At most 6 timers"), "At most 6 timers");
  assert.equal(errorText(400, "Send a name and whole minutes"), "Send a name and whole minutes");
});

test("sentences with a full stop are kept, like the reasons to refuse a firmware file", () => {
  const wrongBoard = "This firmware is for another device. Use the -ota.bin file.";
  const notFirmware = "This is not an OTA firmware file. Use the -ota.bin file.";
  assert.equal(errorText(400, wrongBoard), wrongBoard);
  assert.equal(errorText(400, notFirmware), notFirmware);
  assert.equal(errorText(400, "Body should be json."), "Could not save");
});

test("raw parser and API wording falls back", () => {
  assert.equal(errorText(400, "Could not deserialize json"), "Could not save");
  assert.equal(errorText(400, "empty body"), "Could not save");
  assert.equal(errorText(400, "Body should be json with a version"), "Could not save");
  assert.equal(errorText(400, "admin_password should be text"), "Could not save");
  assert.equal(errorText(400, "InvalidInput"), "Could not save");
});

test("statuses without a usable sentence get plain text", () => {
  assert.equal(errorText(401, ""), "Wrong admin password");
  assert.equal(errorText(409, "conflict"), "The grill is busy, try again");
  assert.equal(errorText(500, ""), "The grill is busy, try again");
  assert.equal(errorText(503, null), "The grill is busy, try again");
  assert.equal(errorText(404, undefined), "Could not save");
});
