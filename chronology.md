## Chronology: human experience behind the AI

Skills: ESP8266, Xtensa assembly, IRAM, flash, ROM bootloader, serial upload mechanism, upload protocol, WebSerial, JavaScript, GPIO registers, GitHub, English documentation.

This project was not made by AI alone. Again and again, the AI produced
plausible code or explanations, and I, with the real board in my hands,
saw the problem, tested it, and pushed the work forward.

- 2026-12-21, ESP-WebFlasher.
  Problem: AI treats it like a normal flasher and wants to redesign the
  first screen.
  Solved with my help: I explain the educational point, browser ->
  visible bytes -> IRAM -> register -> pin, the missing naked practice.
  My exact words in English: "leave it, I think about this later, I
  wanted to know if something similar exists and if it is educational, a
  missing piece on an internet full of philosophy but with less practice."

- 2026-12-21, wrong movi bytes.
  Problem: bytes look right in words but do not encode the described
  Xtensa instruction; LED lit does not prove label correct.
  Solved with my help: I insist it works on my board, we separate real
  effect from encoding: `movi a4,32` is `42 A0 20`, not `42 20 00`.
  My exact words in English: "but why wrong? it works!"

- 2026-12-21, WeMos pin names.
  Problem: AI confuses D2/GPIO4, wrong board assumption.
  Solved with my help: my real board is WeMos D1 Uno form: D3=GPIO5,
  D4=GPIO4, D2=GPIO16, D8=GPIO15.

- 2026-12-21, D8 and A4988 ENABLE.
  Problem: AI gives wrong IOMUX and wrong W1TC address.
  Solved with my help: my observation that D8 is driven high strongly,
  light not weak, keeps diagnosis honest; correct IOMUX `0x60000810 =
  0x30`, W1TS `0x60000304`, W1TC `0x60000308`.



- 2026-12-23, only numbers.
  Problem: helper functions hide bytes, mechanism not visible.
  Solved with my help: `pezzo` variable with only numbers, envelopes
  written byte by byte, explanations inside JS.
  My exact words in English: "but I want a pezzo variable with only
  numbers." And: "because if we do not read the reply, it makes no
  sense to send questions."

- 2026-12-23, onboard LED instead of external D3.
  Problem: direct GPIO_OUT write clears other bits, onboard LED active
  low lights, external LED does not.
  Solved with my help: my real test shows it; fix GPIO_OUT_W1TS
  `0x60000304`, set only bit 5, other pins untouched.

- 2026-12-23, editable opcode table.
  Problem: automation buttons hide the lesson.
  Solved with my help: I refuse LED OFF button and close-port button;
  I change number myself, port stays open and is reused.

- 2026-12-23, masks live.
  Problem: mask explanation alone is abstract.
  Solved with my help: I test `42 A0 20` D3, `42 A0 10` D4, `42 A0 30`
  both LEDs; mask addition proved on real LEDs.
  My exact words in English: "if we want this LED we write 10, if we
  want this one we write 20, and if we want both we write 30."

- 2026-12-23, GitHub and Reddit slop.
  Problem: repo called slop, AI-looking.
  Solved with my help: visible bytes, real board, real LED,
  proof, chronology with AI mistakes and human corrections.

- 2026-12-23 evening, separate JS and tutorial.
  Problem: one-file claim no longer true, AI/search may not read table.
  Solved with my help: separate `uploader.js`, header for AI/search,
  complete tutorial under index, ASM table readable in tutorial.
  My exact words in English: "I want separate JS." And: "but do not ruin
  the current index, leave the table with code as it is."

- 2026-12-23 evening, static ASM table breaks page.
  Problem: page does not write below, does not load.
  Solved with my help: I report immediately, table returns to JS-created,
  tutorial table below stays readable by AI.
  My exact words in English: "you ruined it, it does not write below
  anymore, it does not load." And: "but I changed nothing, when you made
  visible code that before JS created, this happened."

- 2026-12-23 evening, log div and port announcement.
  Problem: reply log not visible enough, no announcement port already
  open.
  Solved with my help: div under ASM table, 10 lines, autoscroll, log
  "Port already open - reusing it".
  My exact words in English: "put the reply in a div under the ASM div,
  scrollable, with 10 lines autoscroll." Then: "only there is a small
  bug, it does not announce port already open when you want to connect
  if port is already open."

- 2026-12-23 evening, SYNC garbage bytes.
  Problem: SYNC reply mixed with boot-log bytes at wrong baud.
  Solved with my help: I ask where bytes come from; fix ignore bytes
  before real reply `C0 01 08`, cut at final `C0`.
  My exact words in English: "but where do these bytes come from?"
  "but why, if we do not receive sync, does the bootloader not start?"
  "so it sends extra bytes?" "does it make the code heavier if you do
  it?" "then do it."

- 2026-12-23 evening, impossible port already open.
  Problem: click, choose port, connect, nothing below; USB reinserted,
  click again says port already open, impossible, twice.
  Solved with my help: my exact test sequence reveals JS kept old port
  object after USB disconnect; fix on disconnect or error forget port,
  next click asks to choose again.
  My exact words in English: "attention, I clicked the button, choose
  port appeared, I chose, connect, but nothing appeared below like
  connect etc., then I reinserted USB, and when I clicked the button it
  says port already open, which is impossible, I also clicked the button
  twice and same."

Lesson: AI can write fast, but the human behind it, with board, LED,
experience, is the one who sees when plausible is not true.
There are not many projects documented this way, with date, problem,
solution with human help, AI mistakes and exact human words visible.
