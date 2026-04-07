<?php
function _oasand_exec() {
	$form['oasand_exec'] = array(
		'#type' => 'markup',
#		'#title' => _('Inspects an execution'),
		'#markup' => '<h2>Inspects an execution</h2>',
#		'#default_value' => variable_get('oabas_disable_antis', FALSE),
#		'#description' => t('Hasy shade of winter.'),
	);
	$form['execute'] = array(
		'#type' => 'submit',
		'#value' => t('Execute'),
		'#submit' => array('_exec_inps'),
		'#class' => 'oa-submission',
#		'#name' => 'leaflet',
	);
#	$form = system_settings_form($form);		// when the default form 'Save settings' needed, grab form avobe into this line and...
#	$form['#submit'][] = '_exec_insp';		// ... submit totaly by this line with the name of a callback. 
	return $form;
}

function _exec_inps() {
	$oa = new OpenAuto();
	$oanod = new OaNod();
	$oaglo = new OaGlo();

	locale_system_update(array('oaglo'));
#	$oaglo->init_lang_fields();

#	drupal_mkdir('public://openauto/hoge/');

#	$oaglo->views_globalizer();


#	$oaglo->types_globalizer();

#	i18n_string_update('home', 'ホーム');
#	i18n_string_translation_update('home', 'Home', 'en');

#	$oanod->fielder();
#		variable_set('site_slogan', $oa->basis['configs']['slogan']);
#	i18n_string_translation_update('blocks:oabas:diver:title', 'Grrr!!!', 'pt-br');
#i18n_string_translation_update('taxonomy:vocabulary:6:name', 'Wee!', 'en');
/*
	#_oaglo_transl8able_nodes();
	$voc = array(
		'vid' => 6,
		'name' => 'Hoge',
		'machine_name' => 'hoge',
		'language' => 'ja',
		'weight' => -100,
	);
	taxonomy_vocabulary_save((object)$voc);

variable_set('i18n_node_options_news', array('required'));

*/
}
?>