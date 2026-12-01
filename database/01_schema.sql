create database zoo;
use zoo;

create table especie
	(nome_cientifico varchar(60) primary key not null,
    nome_popular varchar(60) not null,
    classe varchar(60) not null, -- 'mamifero', 'ave', 'reptil', 'anfibio', 'peixe', 'inseto'
    tipo_alimentacao enum('herbivoro', 'carnivoro', 'onivoro') not null
    );

create table viveiro
	(cod_viveiro int auto_increment primary key not null,
    tipo_viveiro enum('naturalista', 'fechado', 'aquatico') not null
    );
    
create table animal
	(id_pet char(6) primary key not null,
    nome_animal varchar(60) not null,
    altura_cm int,
    peso_kg float,
    data_nasc date,
    pais_origem varchar(60),
    status_vida enum ('vivo', 'morto') not null,
    sexo char(1) not null,
	foto mediumblob,
    id_especie varchar(60) not null,
    id_viveiro int not null,
    
    foreign key (id_especie) references especie(nome_cientifico),
    foreign key (id_viveiro) references viveiro(cod_viveiro)
    );
    
create table departamento
	(cod_dep int auto_increment primary key not null,
    nome varchar(20) not null
    );

create table alimentacao
	(nome_alimento varchar(50) primary key not null,
    fornecedor varchar(60) not null,
    tipo_alimento enum('planta', 'grao', 'carne', 'viva') not null
    );
    
create table visitante
	(cpf_v char(11) primary key not null,
    nome varchar(60) not null,
    data_nasc date not null,
	eh_estudante boolean not null default false
    );

create table manutencao
	(cod_manutencao int not null,
    data_hora_manutencao datetime not null,
    tipo_manutencao varchar(10) not null,
    id_viveiro int,
    
    foreign key (id_viveiro) references viveiro(cod_viveiro),
    primary key (cod_manutencao, id_viveiro, data_hora_manutencao)
    );
    
create table funcionario
	(cpf_f char(11) primary key not null,
    cargo varchar(50) not null,
    nome varchar(60) not null,
    data_nasc date not null,
    cidade varchar(25) not null,
	bairro varchar(25) not null,
	estado char(2) not null,
	numero_casa varchar(40) not null,
	email varchar(70) unique not null,
	data_contratacao date not null,
    salario_atual float,
    sexo char(1),
    id_dep int not null,
    
    foreign key (id_dep) references departamento(cod_dep)
	);

create table ingresso
	(cod_ingresso char(15) primary key not null,
    data_hora datetime not null,
    tipo_ingresso enum('inteira', 'meia', 'gratuita') not null,
    forma_pagamento enum('pix', 'dinheiro', 'credito', 'debito') not null,
    id_visitante char(11) not null,
    id_funcionario char(11) not null,
    
    foreign key (id_visitante) references visitante(cpf_v),
    foreign key (id_funcionario) references funcionario(cpf_f)
    );

create table veterinario
	(rqe char(7) unique not null,
    ano_formacao char(4) not null,
    id_func char(11),
    
    foreign key (id_func) references funcionario(cpf_f)
		on delete cascade,
	primary key (id_func)
    );

create table telefone_func
	(num_telefone char(13) not null,
    id_func char(11),
    
    foreign key (id_func) references funcionario(cpf_f),
    primary key (num_telefone, id_func)
    );

create table faz
    (id_func char(11) not null,
    cod_manutencao int not null,
    id_viveiro int not null,
    data_hora_manutencao datetime not null,
    
    foreign key (id_func) references funcionario(cpf_f),
    foreign key (cod_manutencao, id_viveiro, data_hora_manutencao) references manutencao(cod_manutencao, id_viveiro, data_hora_manutencao),
    primary key (id_func, cod_manutencao, id_viveiro, data_hora_manutencao)
    );

create table come
	(id_alimentacao varchar(50),
    id_pet char(6),
    
    foreign key (id_alimentacao) references alimentacao(nome_alimento),
    foreign key (id_pet) references animal(id_pet),
    primary key (id_alimentacao, id_pet)
    );

create table atende
	(id_func char(11),
    id_pet char(6),
    
    foreign key (id_func) references veterinario(id_func),
    foreign key (id_pet) references animal(id_pet),
	primary key (id_func, id_pet)
    );

    -- alter table animal add column foto mediumblob;     -- ensinado pelo gemini, pq eu nao fazia ideia de que era possivel fazer isso
    -- alter table animal change column foto foto_animal mediumblob;  -- renomeando a coluna para ficar mais intuitivo