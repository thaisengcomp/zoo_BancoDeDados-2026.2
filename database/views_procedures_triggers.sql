use zoo;

-- VIEWS
create view idade_animal as
select animal.id_pet, animal.nome_animal,
	timestampdiff(year, animal.data_nasc, curdate()) as anos,
    timestampdiff(month, animal.data_nasc, curdate()) % 12 as meses
from animal;

create view idade_func as
select funcionario.cpf_f, funcionario.nome,
	timestampdiff(year, funcionario.data_nasc, curdate()) as anos
from funcionario;

-- PROCEDURES: quais animais estao em determinado viveiro
delimiter // 
create procedure animais_no_viveiro (in c_viveiro int)
begin
	select animal.id_pet, animal.nome_animal, especie.nome_popular from animal
    join especie on especie.nome_cientifico = animal.id_especie
    where animal.id_viveiro = c_viveiro;
end //
delimiter ;

-- quem comprou ingresso em determinado dia
delimiter //
create procedure ingressos_no_dia (in data_vendas date)
begin
	select visitante.cpf_v, ingresso.tipo_ingresso, ingresso.forma_pagamento from ingresso
    join visitante on visitante.cpf_v = ingresso.id_visitante
    where date(ingresso.data_hora) = data_vendas;
end //
delimiter ;

-- TRIGGER: ver se o tipo de ingresso inserido eh compativel com a regra
delimiter //
create trigger validacao_tipo_ingresso
before insert on ingresso for each row
begin
    declare idade_visitante int;
    declare eh_gratis boolean;
    declare eh_estudante boolean;

    select timestampdiff(year, visitante.data_nasc, date(new.data_hora)), visitante.eh_estudante
    into idade_visitante, eh_estudante
    from visitante where cpf_v = new.id_visitante;

    set eh_gratis = (idade_visitante <= 10) or (idade_visitante >= 60);

    if eh_gratis and new.tipo_ingresso <> 'gratuita' then
        set new.tipo_ingresso = 'gratuita';

    elseif eh_estudante and new.tipo_ingresso <> 'meia' then
        set new.tipo_ingresso = 'meia';

    elseif eh_estudante = false and eh_gratis = false and new.tipo_ingresso <> 'inteira' then
        set new.tipo_ingresso = 'inteira';
    end if;

end //
delimiter ;
