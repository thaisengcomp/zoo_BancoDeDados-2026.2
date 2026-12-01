use zoo;

select funcionario.nome, departamento.nome from funcionario, departamento
where funcionario.id_dep = departamento.cod_dep;

select visitante.nome from visitante
where visitante.nome like '%A%'
order by visitante.nome asc;

select come.id_alimentacao, animal.nome_animal from come, animal
where come.id_pet = animal.id_pet;

select * from idade_animal;
select idade_animal.nome_animal, idade_animal.anos from idade_animal;
select * from idade_func;

select idade_animal.nome_animal, idade_animal.anos 
from idade_animal
where idade_animal.nome_animal = 'Oogway';

select * from faz;

call animais_no_viveiro(1);

call ingressos_no_dia('2026-11-22');

select especie.nome_popular from especie
where especie.nome_popular not like '%-%';

select funcionario.nome, funcionario.sexo from funcionario;

select animal.id_especie, count(*) from animal group by id_especie;
select animal.id_especie, count(*) from animal group by id_especie having count(*) < 2;

select especie.classe, count(*) from especie group by classe;

select 
	faz.id_viveiro, 
    m.tipo_manutencao, 
    f.nome, 
    faz.data_hora_manutencao
from faz
inner join funcionario f 
	on faz.id_func = f.cpf_f
inner join manutencao m 
	on m.cod_manutencao = faz.cod_manutencao 
	and m.data_hora_manutencao = faz.data_hora_manutencao;

select count(*) from faz;

select funcionario.nome, v.rqe from funcionario
left join veterinario v on funcionario.cpf_f = v.id_func;

select a.tipo_alimento, count(*) from alimentacao a group by tipo_alimento;

select come.id_alimentacao, count(*) from come group by id_alimentacao;

select count(*) from animal;

select animal.nome_animal from animal order by nome_animal asc;

select i.cod_ingresso, i.forma_pagamento from ingresso i where i.forma_pagamento = 'pix';

select count(*) from ingresso;

select i.forma_pagamento, count(*) 
from ingresso i 
group by i.forma_pagamento;

select f.nome, d.nome
from funcionario f
inner join departamento d 
	on f.id_dep = d.cod_dep and d.cod_dep = '5';

select distinct d.nome, f.cargo
from departamento d
inner join funcionario f 
	on f.id_dep = d.cod_dep;