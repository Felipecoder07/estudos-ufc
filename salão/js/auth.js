/**
 * BarberOS — Gerenciamento de Sessão
 */

const SESSION_KEY = 'barberos_session';

const Auth = {
  login(email, senha) {
    const usuario = DB.getUsuarioByEmail(email);
    if (!usuario) return { ok: false, erro: 'E-mail não encontrado.' };
    if (usuario.senha !== senha) return { ok: false, erro: 'Senha incorreta.' };
    const session = {
      usuarioId: usuario.id,
      nome: usuario.nome,
      email: usuario.email,
      perfil: usuario.perfil,
      loginEm: new Date().toISOString(),
    };
    sessionStorage.setItem(SESSION_KEY, JSON.stringify(session));
    return { ok: true, usuario, session };
  },

  logout() {
    sessionStorage.removeItem(SESSION_KEY);
    window.location.href = '/index.html';
  },

  getSession() {
    const raw = sessionStorage.getItem(SESSION_KEY);
    if (!raw) return null;
    return JSON.parse(raw);
  },

  getUsuarioAtual() {
    const session = this.getSession();
    if (!session) return null;
    return DB.getUsuarioById(session.usuarioId);
  },

  isLoggedIn() {
    return !!this.getSession();
  },

  isPerfil(perfil) {
    const s = this.getSession();
    return s && s.perfil === perfil;
  },

  // Guards: redireciona se não autenticado
  requireLogin(redirectTo = '/index.html') {
    if (!this.isLoggedIn()) {
      window.location.href = redirectTo;
      return false;
    }
    return true;
  },

  requirePerfil(perfil, redirectTo = '/index.html') {
    if (!this.isLoggedIn() || !this.isPerfil(perfil)) {
      window.location.href = redirectTo;
      return false;
    }
    return true;
  },

  requirePerfilOu(perfis, redirectTo = '/index.html') {
    const s = this.getSession();
    if (!s || !perfis.includes(s.perfil)) {
      window.location.href = redirectTo;
      return false;
    }
    return true;
  },
};

window.Auth = Auth;
