const $ = id => document.getElementById(id);
let cards = [], index = 0, showingAnswer = false, editingId = null;

function render() {
  const card = cards[index];
  $("counter").textContent = card ? `Card ${index + 1} of ${cards.length}` : "No cards yet";
  $("side").textContent = showingAnswer ? "Answer" : "Question";
  $("text").textContent = card ? (showingAnswer ? card.answer : card.question) : "Add your first card below.";
  $("flip").textContent = showingAnswer ? "Show Question" : "Show Answer";
  $("prev").disabled = index <= 0;
  $("next").disabled = index >= cards.length - 1;
  ["flip", "edit", "delete"].forEach(id => $(id).disabled = !card);
}

// Sends a request to the C++ backend, which replies with the full card list.
async function api(method, url, data) {
  $("error").textContent = "";
  try {
    const res = await fetch(url, { method, body: data && new URLSearchParams(data) });
    if (!res.ok) throw new Error(await res.text());
    cards = await res.json();
    index = Math.max(0, Math.min(index, cards.length - 1));
    return true;
  } catch (e) {
    $("error").textContent = `Request failed. Check that the server is running. (${e.message})`;
    return false;
  }
}

function resetForm() {
  editingId = null;
  $("form").reset();
  $("formTitle").textContent = "Add a card";
  $("save").textContent = "Add card";
  $("cancel").hidden = true;
}

function move(step) { index += step; showingAnswer = false; resetForm(); render(); }
$("prev").onclick = () => move(-1);
$("next").onclick = () => move(1);
$("cancel").onclick = resetForm;

$("flip").onclick = () => {
  showingAnswer = !showingAnswer;
  $("card").classList.remove("flip");
  void $("card").offsetWidth; // restart the animation
  $("card").classList.add("flip");
  render();
};

$("edit").onclick = () => {
  const card = cards[index];
  editingId = card.id;
  $("question").value = card.question;
  $("answer").value = card.answer;
  $("formTitle").textContent = "Edit card";
  $("save").textContent = "Save changes";
  $("cancel").hidden = false;
  $("question").focus();
};

$("delete").onclick = async () => {
  if (!confirm("Delete this card?")) return;
  if (await api("DELETE", `/api/cards/${cards[index].id}`)) { showingAnswer = false; resetForm(); render(); }
};

$("form").onsubmit = async e => {
  e.preventDefault();
  const data = { question: $("question").value.trim(), answer: $("answer").value.trim() };
  if (!data.question || !data.answer) { $("error").textContent = "Fill in both fields."; return; }
  const adding = editingId === null;
  const ok = await api(adding ? "POST" : "PUT", adding ? "/api/cards" : `/api/cards/${editingId}`, data);
  if (!ok) return;
  if (adding) index = cards.length - 1;
  showingAnswer = false;
  resetForm();
  render();
};

api("GET", "/api/cards").then(render);
