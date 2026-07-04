/**
 * BarberOS — Camada de Dados (localStorage)
 * Simula um banco de dados completo no navegador.
 */

const DB_KEY = 'barberos_db';

const SEED_DATA = {
  usuarios: [
    { id: 'u1', nome: 'Admin Master', email: 'admin@barberos.com', telefone: '11999990000', senha: 'admin123', perfil: 'admin', criadoEm: '2024-01-01T00:00:00' },
    { id: 'u2', nome: 'Carlos Mendes', email: 'carlos@barberos.com', telefone: '11988881111', senha: 'barber123', perfil: 'barbeiro', criadoEm: '2024-01-05T00:00:00' },
    { id: 'u3', nome: 'Rafael Lima', email: 'rafael@barberos.com', telefone: '11977772222', senha: 'barber123', perfil: 'barbeiro', criadoEm: '2024-01-05T00:00:00' },
    { id: 'u4', nome: 'Diego Santos', email: 'diego@barberos.com', telefone: '11966663333', senha: 'barber123', perfil: 'barbeiro', criadoEm: '2024-01-10T00:00:00' },
    { id: 'u5', nome: 'João Silva', email: 'joao@email.com', telefone: '11955554444', senha: '123456', perfil: 'cliente', criadoEm: '2024-02-01T00:00:00' },
    { id: 'u6', nome: 'Pedro Costa', email: 'pedro@email.com', telefone: '11944445555', senha: '123456', perfil: 'cliente', criadoEm: '2024-02-10T00:00:00' },
    { id: 'u7', nome: 'Lucas Oliveira', email: 'lucas@email.com', telefone: '11933336666', senha: '123456', perfil: 'cliente', criadoEm: '2024-03-01T00:00:00' },
    { id: 'u8', nome: 'Mateus Rocha', email: 'mateus@email.com', telefone: '11922227777', senha: '123456', perfil: 'cliente', criadoEm: '2024-03-15T00:00:00' },
  ],
  clientes: [
    { id: 'c1', usuarioId: 'u5', dataNascimento: '1995-06-15', pontosFidelidade: 70, totalGasto: 350, totalVisitas: 7, ultimoAtendimento: '2024-11-20' },
    { id: 'c2', usuarioId: 'u6', dataNascimento: '1990-03-22', pontosFidelidade: 40, totalGasto: 200, totalVisitas: 4, ultimoAtendimento: '2024-11-15' },
    { id: 'c3', usuarioId: 'u7', dataNascimento: '1998-11-08', pontosFidelidade: 20, totalGasto: 100, totalVisitas: 2, ultimoAtendimento: '2024-10-30' },
    { id: 'c4', usuarioId: 'u8', dataNascimento: '2000-07-19', pontosFidelidade: 10, totalGasto: 50, totalVisitas: 1, ultimoAtendimento: '2024-11-01' },
  ],
  barbeiros: [
    { id: 'b1', usuarioId: 'u2', fotoUrl: '', especialidade: 'Corte Clássico & Barba', comissaoPct: 40, status: 'ativo', horarioInicio: '09:00', horarioFim: '19:00', diasTrabalho: [1,2,3,4,5,6], intervaloMin: 30 },
    { id: 'b2', usuarioId: 'u3', fotoUrl: '', especialidade: 'Degradê & Pigmentação', comissaoPct: 45, status: 'ativo', horarioInicio: '10:00', horarioFim: '20:00', diasTrabalho: [1,2,3,4,5,6], intervaloMin: 30 },
    { id: 'b3', usuarioId: 'u4', fotoUrl: '', especialidade: 'Corte Infantil & Sobrancelha', comissaoPct: 40, status: 'ativo', horarioInicio: '09:00', horarioFim: '18:00', diasTrabalho: [2,3,4,5,6], intervaloMin: 30 },
  ],
  servicos: [
    { id: 's1', nome: 'Corte Masculino', descricao: 'Corte clássico ou moderno com acabamento perfeito', valor: 50, duracaoMin: 40, ativo: true, icone: '✂️' },
    { id: 's2', nome: 'Corte Infantil', descricao: 'Corte especial para crianças até 12 anos', valor: 35, duracaoMin: 30, ativo: true, icone: '👦' },
    { id: 's3', nome: 'Barba', descricao: 'Aparagem e modelagem de barba com navalha', valor: 40, duracaoMin: 30, ativo: true, icone: '🪒' },
    { id: 's4', nome: 'Corte + Barba', descricao: 'Combo completo: corte e barba com acabamento', valor: 80, duracaoMin: 70, ativo: true, icone: '💈' },
    { id: 's5', nome: 'Pigmentação', descricao: 'Cobertura de falhas e pigmentação capilar', valor: 70, duracaoMin: 50, ativo: true, icone: '🎨' },
    { id: 's6', nome: 'Sobrancelha', descricao: 'Design e aparagem de sobrancelha masculina', valor: 25, duracaoMin: 20, ativo: true, icone: '⚡' },
  ],
  agendamentos: [
    { id: 'ag1', clienteId: 'c1', barbeiroId: 'b1', servicoId: 's4', dataHora: getTodayAt('09:00'), status: 'confirmado', confirmadoCliente: true, formaPagamento: '', criadoEm: '2024-11-25T08:00:00' },
    { id: 'ag2', clienteId: 'c2', barbeiroId: 'b2', servicoId: 's1', dataHora: getTodayAt('10:00'), status: 'pendente', confirmadoCliente: false, formaPagamento: '', criadoEm: '2024-11-25T09:00:00' },
    { id: 'ag3', clienteId: 'c3', barbeiroId: 'b1', servicoId: 's3', dataHora: getTodayAt('11:00'), status: 'pendente', confirmadoCliente: false, formaPagamento: '', criadoEm: '2024-11-25T10:00:00' },
    { id: 'ag4', clienteId: 'c4', barbeiroId: 'b3', servicoId: 's2', dataHora: getTodayAt('14:00'), status: 'confirmado', confirmadoCliente: true, formaPagamento: '', criadoEm: '2024-11-25T11:00:00' },
    { id: 'ag5', clienteId: 'c1', barbeiroId: 'b2', servicoId: 's5', dataHora: getTodayAt('15:30'), status: 'pendente', confirmadoCliente: false, formaPagamento: '', criadoEm: '2024-11-25T12:00:00' },
    { id: 'ag6', clienteId: 'c2', barbeiroId: 'b3', servicoId: 's6', dataHora: getTomorrowAt('09:30'), status: 'pendente', confirmadoCliente: false, formaPagamento: '', criadoEm: '2024-11-25T13:00:00' },
    // Agendamentos passados realizados
    { id: 'ag7', clienteId: 'c1', barbeiroId: 'b1', servicoId: 's1', dataHora: getPastDate(7, '10:00'), status: 'realizado', confirmadoCliente: true, formaPagamento: 'pix', criadoEm: getPastDate(8, '08:00') },
    { id: 'ag8', clienteId: 'c2', barbeiroId: 'b2', servicoId: 's4', dataHora: getPastDate(5, '14:00'), status: 'realizado', confirmadoCliente: true, formaPagamento: 'cartao_credito', criadoEm: getPastDate(6, '09:00') },
    { id: 'ag9', clienteId: 'c3', barbeiroId: 'b1', servicoId: 's3', dataHora: getPastDate(3, '11:00'), status: 'realizado', confirmadoCliente: true, formaPagamento: 'dinheiro', criadoEm: getPastDate(4, '10:00') },
    { id: 'ag10', clienteId: 'c1', barbeiroId: 'b3', servicoId: 's6', dataHora: getPastDate(2, '16:00'), status: 'realizado', confirmadoCliente: true, formaPagamento: 'pix', criadoEm: getPastDate(3, '08:00') },
    { id: 'ag11', clienteId: 'c4', barbeiroId: 'b2', servicoId: 's1', dataHora: getPastDate(1, '09:00'), status: 'realizado', confirmadoCliente: true, formaPagamento: 'cartao_debito', criadoEm: getPastDate(2, '07:00') },
    { id: 'ag12', clienteId: 'c2', barbeiroId: 'b1', servicoId: 's3', dataHora: getPastDate(1, '15:00'), status: 'cancelado', confirmadoCliente: false, formaPagamento: '', criadoEm: getPastDate(2, '14:00') },
  ],
  pagamentos: [
    { id: 'pg1', agendamentoId: 'ag7', valor: 50, formaPagamento: 'pix', pagoEm: getPastDate(7, '10:45') },
    { id: 'pg2', agendamentoId: 'ag8', valor: 80, formaPagamento: 'cartao_credito', pagoEm: getPastDate(5, '14:75') },
    { id: 'pg3', agendamentoId: 'ag9', valor: 40, formaPagamento: 'dinheiro', pagoEm: getPastDate(3, '11:35') },
    { id: 'pg4', agendamentoId: 'ag10', valor: 25, formaPagamento: 'pix', pagoEm: getPastDate(2, '16:25') },
    { id: 'pg5', agendamentoId: 'ag11', valor: 50, formaPagamento: 'cartao_debito', pagoEm: getPastDate(1, '09:45') },
  ],
  avaliacoes: [
    { id: 'av1', agendamentoId: 'ag7', clienteId: 'c1', barbeiroId: 'b1', notaAtendimento: 5, notaQualidade: 5, notaPontualidade: 4, comentario: 'Excelente serviço!', criadoEm: getPastDate(7, '11:00') },
    { id: 'av2', agendamentoId: 'ag8', clienteId: 'c2', barbeiroId: 'b2', notaAtendimento: 5, notaQualidade: 4, notaPontualidade: 5, comentario: 'Muito bom, recomendo!', criadoEm: getPastDate(5, '15:00') },
    { id: 'av3', agendamentoId: 'ag9', clienteId: 'c3', barbeiroId: 'b1', notaAtendimento: 4, notaQualidade: 5, notaPontualidade: 4, comentario: 'Ótimo trabalho.', criadoEm: getPastDate(3, '12:00') },
  ],
  folgas: [],
  bloqueios: [],
};

function getTodayAt(hora) {
  const d = new Date();
  const [h, m] = hora.split(':');
  d.setHours(parseInt(h), parseInt(m), 0, 0);
  return d.toISOString();
}

function getTomorrowAt(hora) {
  const d = new Date();
  d.setDate(d.getDate() + 1);
  const [h, m] = hora.split(':');
  d.setHours(parseInt(h), parseInt(m), 0, 0);
  return d.toISOString();
}

function getPastDate(diasAtras, hora) {
  const d = new Date();
  d.setDate(d.getDate() - diasAtras);
  const [h, m] = hora.split(':');
  d.setHours(parseInt(h), parseInt(m || '00'), 0, 0);
  return d.toISOString();
}

// ─── Core DB API ──────────────────────────────────────────────────────────────

const DB = {
  _data: null,

  load() {
    if (this._data) return this._data;
    const raw = localStorage.getItem(DB_KEY);
    if (raw) {
      this._data = JSON.parse(raw);
    } else {
      this._data = JSON.parse(JSON.stringify(SEED_DATA));
      this.save();
    }
    return this._data;
  },

  save() {
    localStorage.setItem(DB_KEY, JSON.stringify(this._data));
  },

  reset() {
    this._data = JSON.parse(JSON.stringify(SEED_DATA));
    this.save();
  },

  // ── Usuários ────────────────────────────────────────────────────────────────
  getUsuarios() { return this.load().usuarios; },
  getUsuarioById(id) { return this.load().usuarios.find(u => u.id === id); },
  getUsuarioByEmail(email) { return this.load().usuarios.find(u => u.email === email.toLowerCase()); },
  addUsuario(usuario) {
    const db = this.load();
    usuario.id = 'u' + Date.now();
    usuario.email = usuario.email.toLowerCase();
    usuario.criadoEm = new Date().toISOString();
    db.usuarios.push(usuario);
    this.save();
    return usuario;
  },
  updateUsuario(id, changes) {
    const db = this.load();
    const idx = db.usuarios.findIndex(u => u.id === id);
    if (idx >= 0) { db.usuarios[idx] = { ...db.usuarios[idx], ...changes }; this.save(); }
    return db.usuarios[idx];
  },
  deleteUsuario(id) {
    const db = this.load();
    db.usuarios = db.usuarios.filter(u => u.id !== id);
    this.save();
  },

  // ── Clientes ────────────────────────────────────────────────────────────────
  getClientes() { return this.load().clientes; },
  getClienteById(id) { return this.load().clientes.find(c => c.id === id); },
  getClienteByUsuarioId(uid) { return this.load().clientes.find(c => c.usuarioId === uid); },
  addCliente(cliente) {
    const db = this.load();
    cliente.id = 'c' + Date.now();
    cliente.pontosFidelidade = 0;
    cliente.totalGasto = 0;
    cliente.totalVisitas = 0;
    cliente.ultimoAtendimento = null;
    db.clientes.push(cliente);
    this.save();
    return cliente;
  },
  updateCliente(id, changes) {
    const db = this.load();
    const idx = db.clientes.findIndex(c => c.id === id);
    if (idx >= 0) { db.clientes[idx] = { ...db.clientes[idx], ...changes }; this.save(); }
    return db.clientes[idx];
  },

  // ── Barbeiros ───────────────────────────────────────────────────────────────
  getBarbeiros() { return this.load().barbeiros; },
  getBarbeiroById(id) { return this.load().barbeiros.find(b => b.id === id); },
  getBarbeiroByUsuarioId(uid) { return this.load().barbeiros.find(b => b.usuarioId === uid); },
  addBarbeiro(barbeiro) {
    const db = this.load();
    barbeiro.id = 'b' + Date.now();
    db.barbeiros.push(barbeiro);
    this.save();
    return barbeiro;
  },
  updateBarbeiro(id, changes) {
    const db = this.load();
    const idx = db.barbeiros.findIndex(b => b.id === id);
    if (idx >= 0) { db.barbeiros[idx] = { ...db.barbeiros[idx], ...changes }; this.save(); }
    return db.barbeiros[idx];
  },
  deleteBarbeiro(id) {
    const db = this.load();
    const b = db.barbeiros.find(b => b.id === id);
    if (b) { DB.deleteUsuario(b.usuarioId); }
    db.barbeiros = db.barbeiros.filter(b => b.id !== id);
    this.save();
  },

  // ── Serviços ────────────────────────────────────────────────────────────────
  getServicos() { return this.load().servicos; },
  getServicoById(id) { return this.load().servicos.find(s => s.id === id); },
  addServico(servico) {
    const db = this.load();
    servico.id = 's' + Date.now();
    db.servicos.push(servico);
    this.save();
    return servico;
  },
  updateServico(id, changes) {
    const db = this.load();
    const idx = db.servicos.findIndex(s => s.id === id);
    if (idx >= 0) { db.servicos[idx] = { ...db.servicos[idx], ...changes }; this.save(); }
    return db.servicos[idx];
  },
  deleteServico(id) {
    const db = this.load();
    db.servicos = db.servicos.filter(s => s.id !== id);
    this.save();
  },

  // ── Agendamentos ─────────────────────────────────────────────────────────────
  getAgendamentos() { return this.load().agendamentos; },
  getAgendamentoById(id) { return this.load().agendamentos.find(a => a.id === id); },
  getAgendamentosByCliente(clienteId) { return this.load().agendamentos.filter(a => a.clienteId === clienteId); },
  getAgendamentosByBarbeiro(barbeiroId) { return this.load().agendamentos.filter(a => a.barbeiroId === barbeiroId); },
  getAgendamentosByData(dataStr) {
    return this.load().agendamentos.filter(a => a.dataHora.startsWith(dataStr));
  },
  addAgendamento(ag) {
    const db = this.load();
    ag.id = 'ag' + Date.now();
    ag.criadoEm = new Date().toISOString();
    ag.status = 'pendente';
    ag.confirmadoCliente = false;
    db.agendamentos.push(ag);
    this.save();
    return ag;
  },
  updateAgendamento(id, changes) {
    const db = this.load();
    const idx = db.agendamentos.findIndex(a => a.id === id);
    if (idx >= 0) { db.agendamentos[idx] = { ...db.agendamentos[idx], ...changes }; this.save(); }
    return db.agendamentos[idx];
  },
  cancelarAgendamento(id) {
    return this.updateAgendamento(id, { status: 'cancelado' });
  },

  // ── Horários disponíveis ────────────────────────────────────────────────────
  getHorariosDisponiveis(barbeiroId, dataStr, servicoDuracao) {
    const barbeiro = this.getBarbeiroById(barbeiroId);
    if (!barbeiro) return [];
    const data = new Date(dataStr + 'T00:00:00');
    const diaSemana = data.getDay(); // 0=Dom, 1=Seg...
    if (!barbeiro.diasTrabalho.includes(diaSemana)) return [];

    const [hIni, mIni] = barbeiro.horarioInicio.split(':').map(Number);
    const [hFim, mFim] = barbeiro.horarioFim.split(':').map(Number);
    const inicioMin = hIni * 60 + mIni;
    const fimMin = hFim * 60 + mFim;
    const intervalo = barbeiro.intervaloMin || 30;

    // Agendamentos existentes para esse barbeiro nesse dia
    const agendados = this.getAgendamentos().filter(a =>
      a.barbeiroId === barbeiroId &&
      a.dataHora.startsWith(dataStr) &&
      a.status !== 'cancelado'
    ).map(a => {
      const dt = new Date(a.dataHora);
      const minInicio = dt.getHours() * 60 + dt.getMinutes();
      const sv = this.getServicoById(a.servicoId);
      const dur = sv ? sv.duracaoMin : 30;
      return { inicio: minInicio, fim: minInicio + dur };
    });

    const horarios = [];
    const agora = new Date();
    const ehHoje = dataStr === agora.toISOString().split('T')[0];

    for (let t = inicioMin; t + servicoDuracao <= fimMin; t += intervalo) {
      // Verificar conflito
      const conflito = agendados.some(a => t < a.fim && t + servicoDuracao > a.inicio);
      if (conflito) continue;

      // Se for hoje, ignorar horários passados
      if (ehHoje) {
        const agoraMin = agora.getHours() * 60 + agora.getMinutes();
        if (t <= agoraMin) continue;
      }

      const h = Math.floor(t / 60).toString().padStart(2, '0');
      const m = (t % 60).toString().padStart(2, '0');
      horarios.push(`${h}:${m}`);
    }
    return horarios;
  },

  // ── Pagamentos ──────────────────────────────────────────────────────────────
  getPagamentos() { return this.load().pagamentos; },
  addPagamento(pagamento) {
    const db = this.load();
    pagamento.id = 'pg' + Date.now();
    pagamento.pagoEm = new Date().toISOString();
    db.pagamentos.push(pagamento);
    // Marcar agendamento como realizado
    this.updateAgendamento(pagamento.agendamentoId, { status: 'realizado', formaPagamento: pagamento.formaPagamento });
    this.save();
    return pagamento;
  },

  // ── Avaliações ──────────────────────────────────────────────────────────────
  getAvaliacoes() { return this.load().avaliacoes; },
  addAvaliacao(av) {
    const db = this.load();
    av.id = 'av' + Date.now();
    av.criadoEm = new Date().toISOString();
    db.avaliacoes.push(av);
    this.save();
    return av;
  },

  // ── Relatórios ──────────────────────────────────────────────────────────────
  getDashboardStats() {
    const hoje = new Date().toISOString().split('T')[0];
    const ags = this.getAgendamentos();
    const pgs = this.getPagamentos();

    const agendamentosHoje = ags.filter(a => a.dataHora.startsWith(hoje));
    const semanaStart = new Date();
    semanaStart.setDate(semanaStart.getDate() - semanaStart.getDay());
    const agendamentosSemana = ags.filter(a => new Date(a.dataHora) >= semanaStart);

    const mesStart = new Date(new Date().getFullYear(), new Date().getMonth(), 1);
    const pgsMes = pgs.filter(p => new Date(p.pagoEm) >= mesStart);
    const pgsHoje = pgs.filter(p => p.pagoEm.startsWith(hoje));
    const pgsAno = pgs.filter(p => new Date(p.pagoEm).getFullYear() === new Date().getFullYear());

    const realizados = ags.filter(a => a.status === 'realizado').length;
    const totalAgs = ags.filter(a => a.status !== 'cancelado').length;

    return {
      agendamentosHoje: agendamentosHoje.length,
      agendamentosSemana: agendamentosSemana.length,
      clientesCadastrados: this.getClientes().length,
      servicosRealizados: realizados,
      taxaComparecimento: totalAgs > 0 ? Math.round((realizados / totalAgs) * 100) : 0,
      receitaHoje: pgsHoje.reduce((s, p) => s + p.valor, 0),
      receitaMes: pgsMes.reduce((s, p) => s + p.valor, 0),
      receitaAno: pgsAno.reduce((s, p) => s + p.valor, 0),
    };
  },

  getFaturamentoPorBarbeiro() {
    const result = [];
    const barbeiros = this.getBarbeiros();
    const pgs = this.getPagamentos();
    const ags = this.getAgendamentos();

    barbeiros.forEach(b => {
      const usuario = this.getUsuarioById(b.usuarioId);
      const agsBarbeiro = ags.filter(a => a.barbeiroId === b.id && a.status === 'realizado');
      const pgsBarbeiro = pgs.filter(p => agsBarbeiro.some(a => a.id === p.agendamentoId));
      const totalBruto = pgsBarbeiro.reduce((s, p) => s + p.valor, 0);
      const comissao = totalBruto * (b.comissaoPct / 100);
      result.push({
        barbeiroId: b.id,
        nome: usuario ? usuario.nome : 'Barbeiro',
        totalAtendimentos: agsBarbeiro.length,
        totalBruto,
        comissao,
        comissaoPct: b.comissaoPct,
      });
    });
    return result;
  },

  getServicosMaisRealizados() {
    const ags = this.getAgendamentos().filter(a => a.status === 'realizado');
    const count = {};
    ags.forEach(a => {
      count[a.servicoId] = (count[a.servicoId] || 0) + 1;
    });
    return this.getServicos().map(s => ({
      ...s,
      quantidade: count[s.id] || 0,
    })).sort((a, b) => b.quantidade - a.quantidade);
  },
};

window.DB = DB;
