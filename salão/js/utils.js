/**
 * BarberOS — Utilitários
 */

// ── Formatadores ─────────────────────────────────────────────────────────────

function formatMoeda(valor) {
  return new Intl.NumberFormat('pt-BR', { style: 'currency', currency: 'BRL' }).format(valor || 0);
}

function formatData(isoStr, opts = {}) {
  if (!isoStr) return '—';
  return new Date(isoStr).toLocaleDateString('pt-BR', opts);
}

function formatDataHora(isoStr) {
  if (!isoStr) return '—';
  return new Date(isoStr).toLocaleString('pt-BR', {
    day: '2-digit', month: '2-digit', year: 'numeric',
    hour: '2-digit', minute: '2-digit',
  });
}

function formatHora(isoStr) {
  if (!isoStr) return '—';
  return new Date(isoStr).toLocaleTimeString('pt-BR', { hour: '2-digit', minute: '2-digit' });
}

function formatDuracao(min) {
  if (min < 60) return `${min} min`;
  const h = Math.floor(min / 60);
  const m = min % 60;
  return m > 0 ? `${h}h ${m}min` : `${h}h`;
}

function diaSemanaStr(numero) {
  return ['Dom', 'Seg', 'Ter', 'Qua', 'Qui', 'Sex', 'Sáb'][numero];
}

function nomeMes(numero) {
  return ['Janeiro','Fevereiro','Março','Abril','Maio','Junho',
          'Julho','Agosto','Setembro','Outubro','Novembro','Dezembro'][numero];
}

function dataISO(date) {
  return date.toISOString().split('T')[0];
}

function hojeISO() {
  return dataISO(new Date());
}

function starsHTML(nota, max = 5) {
  let html = '';
  for (let i = 1; i <= max; i++) {
    html += `<span class="${i <= nota ? 'star filled' : 'star'}">★</span>`;
  }
  return html;
}

// ── Status Badge ─────────────────────────────────────────────────────────────

function statusBadge(status) {
  const map = {
    pendente: { label: 'Pendente', cls: 'badge-warning' },
    confirmado: { label: 'Confirmado', cls: 'badge-success' },
    cancelado: { label: 'Cancelado', cls: 'badge-danger' },
    realizado: { label: 'Realizado', cls: 'badge-info' },
  };
  const s = map[status] || { label: status, cls: 'badge-secondary' };
  return `<span class="badge ${s.cls}">${s.label}</span>`;
}

function formaPagamentoLabel(fp) {
  const map = {
    dinheiro: '💵 Dinheiro',
    pix: '📱 PIX',
    cartao_debito: '💳 Débito',
    cartao_credito: '💳 Crédito',
  };
  return map[fp] || fp || '—';
}

// ── Toast Notifications ───────────────────────────────────────────────────────

function toast(msg, tipo = 'success', duracao = 3500) {
  const container = document.getElementById('toast-container') || createToastContainer();
  const el = document.createElement('div');
  el.className = `toast toast-${tipo}`;
  el.innerHTML = `
    <span class="toast-icon">${tipo === 'success' ? '✓' : tipo === 'error' ? '✕' : tipo === 'warning' ? '⚠' : 'ℹ'}</span>
    <span class="toast-msg">${msg}</span>
  `;
  container.appendChild(el);
  requestAnimationFrame(() => el.classList.add('show'));
  setTimeout(() => {
    el.classList.remove('show');
    setTimeout(() => el.remove(), 300);
  }, duracao);
}

function createToastContainer() {
  const c = document.createElement('div');
  c.id = 'toast-container';
  document.body.appendChild(c);
  return c;
}

// ── Modal ──────────────────────────────────────────────────────────────────

function showModal(id) {
  const m = document.getElementById(id);
  if (m) { m.classList.add('open'); document.body.style.overflow = 'hidden'; }
}

function hideModal(id) {
  const m = document.getElementById(id);
  if (m) { m.classList.remove('open'); document.body.style.overflow = ''; }
}

function setupModalClose() {
  document.querySelectorAll('.modal-overlay').forEach(overlay => {
    overlay.addEventListener('click', function(e) {
      if (e.target === this) hideModal(this.id);
    });
  });
  document.querySelectorAll('[data-close-modal]').forEach(btn => {
    btn.addEventListener('click', () => hideModal(btn.dataset.closeModal));
  });
}

// ── Confirmação ───────────────────────────────────────────────────────────────

function confirmar(mensagem) {
  return new Promise(resolve => {
    const modal = document.createElement('div');
    modal.className = 'modal-overlay open confirm-modal';
    modal.innerHTML = `
      <div class="modal-content confirm-box">
        <div class="confirm-icon">⚠️</div>
        <p class="confirm-msg">${mensagem}</p>
        <div class="confirm-actions">
          <button class="btn btn-ghost" id="confirm-cancel">Cancelar</button>
          <button class="btn btn-danger" id="confirm-ok">Confirmar</button>
        </div>
      </div>
    `;
    document.body.appendChild(modal);
    document.body.style.overflow = 'hidden';
    modal.querySelector('#confirm-ok').onclick = () => { modal.remove(); document.body.style.overflow = ''; resolve(true); };
    modal.querySelector('#confirm-cancel').onclick = () => { modal.remove(); document.body.style.overflow = ''; resolve(false); };
  });
}

// ── Iniciais Avatar ──────────────────────────────────────────────────────────

function getIniciais(nome) {
  if (!nome) return '?';
  const parts = nome.trim().split(' ');
  if (parts.length >= 2) return (parts[0][0] + parts[parts.length - 1][0]).toUpperCase();
  return parts[0].slice(0, 2).toUpperCase();
}

function avatarHTML(nome, size = 40) {
  return `<div class="avatar" style="width:${size}px;height:${size}px;font-size:${size * 0.38}px">${getIniciais(nome)}</div>`;
}

// ── Renderização de Usuário Logado ────────────────────────────────────────────

function renderUserInfo() {
  const session = Auth.getSession();
  if (!session) return;
  document.querySelectorAll('.user-name').forEach(el => el.textContent = session.nome);
  document.querySelectorAll('.user-perfil').forEach(el => el.textContent =
    session.perfil === 'admin' ? 'Administrador' :
    session.perfil === 'barbeiro' ? 'Barbeiro' : 'Cliente');
  document.querySelectorAll('.user-avatar').forEach(el => {
    el.innerHTML = getIniciais(session.nome);
  });
}

// ── Link ativo no sidebar ────────────────────────────────────────────────────

function setActiveNavLink() {
  const path = window.location.pathname;
  document.querySelectorAll('.sidebar-nav a').forEach(link => {
    if (link.getAttribute('href') && path.endsWith(link.getAttribute('href').replace('../', '').replace('./', ''))) {
      link.classList.add('active');
    }
  });
}

// Exportar globalmente
window.formatMoeda = formatMoeda;
window.formatData = formatData;
window.formatDataHora = formatDataHora;
window.formatHora = formatHora;
window.formatDuracao = formatDuracao;
window.diaSemanaStr = diaSemanaStr;
window.nomeMes = nomeMes;
window.dataISO = dataISO;
window.hojeISO = hojeISO;
window.starsHTML = starsHTML;
window.statusBadge = statusBadge;
window.formaPagamentoLabel = formaPagamentoLabel;
window.toast = toast;
window.showModal = showModal;
window.hideModal = hideModal;
window.setupModalClose = setupModalClose;
window.confirmar = confirmar;
window.getIniciais = getIniciais;
window.avatarHTML = avatarHTML;
window.renderUserInfo = renderUserInfo;
window.setActiveNavLink = setActiveNavLink;
