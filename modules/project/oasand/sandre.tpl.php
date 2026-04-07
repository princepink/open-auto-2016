<h2><?php echo t('Configure OpenAuto settings.'); ?></h2>
<p><a href="/admin/modules#edit-modules-openauto">OpenAuto Modules</a></p>

<?php
global $language, $router_item, $base_url, $theme_key, $theme, $custom_theme, $user;
$m_root = _oa_dir();

$oa = new OpenAuto();
$glo = new OaGlo();
$nav = new OaNav();
$vis = new OaVis();
$oax = new OaXpress();
$nod = new OaNod();

$a['hoge'] = 'Hoge';
$a['mage'] = 'Mage';
$a['fuga'] = 'Fuga';
$b['hoge'] = 'Boo';
$b['hage'] = 'Hage';
#dpm(node_type_load('service'));
$a += $b;
?>
<h2>Sandra alive!</h2>

<pre>i: <?php print_r($nod->ini); ?></pre>
<pre>a: <?php print_r(key($a)); ?></pre>

<?php
/*

<pre>a1: <?php print_r($array1); ?></pre>
<pre>a3: <?php print_r($array3); ?></pre>

<pre>c: <?php print_r(views_get_view('clone_of_openauto_')); ?></pre>
<pre>s: <?php print_r(views_get_view('service')); ?></pre>

<pre>ntgt: <?php print_r(field_info_field('field_visage')); ?></pre>

<pre>tgv: <?php print_r(taxonomy_get_vocabularies()); ?></pre>
<pre>tvgn: <?php print_r(taxonomy_vocabulary_get_names()); ?></pre>
<pre>fs: <?php print_r(field_info_fields()); ?></pre>

<pre>nd: <?php print_r(field_bundle_settings('node', 'news')); ?></pre>
<pre>lf: <?php var_dump(field_info_instance('node', 'language', 'news')); ?></pre>
<pre>n: <?php print_r(node_load(10)); ?></pre>


<pre>f2: <?php print_r(file_create_url($f2)); ?></pre>
<pre>dr: <?php print_r(drupal_realpath($file->uri)); ?></pre>
<pre>fcu: <?php print_r(file_create_url($file->uri)); ?></pre>
<pre>cp: <?php echo conf_path(); ?></pre>
<pre>: <?php echo variable_get('file_public_path', conf_path() . '/files'); ?></pre>
<pre>n: <?php print_r($oax->theme_xtra_dfaults()); ?></pre>
<pre>c: <?php print_r($oax->theme_xtra_dfaults('crescent')); ?></pre>
<pre>dr: <?php echo DRUPAL_ROOT; ?></pre>


<pre>imgs: <?php print_r($images); ?></pre>
<pre>t: <?php echo $theme; ?></pre>
<pre>td: <?php echo variable_get('theme_default'); ?></pre>
<pre>dgp: <?php echo drupal_get_path('theme', 'crescent'); ?></pre>
<pre>ptt: <?php echo path_to_theme(); ?></pre> 

<pre>vg: <?php var_dump(variable_get('theme_default')); ?></pre>
<pre>def: <?php var_dump(theme_get_setting('oa_default_logo_smart', 'crescent')); ?></pre>
<pre>themes: <?php print_r($vis->themes); ?></pre>
<pre>logo: <?php var_dump(theme_get_setting('logo', 'openaqua')); ?></pre>
<pre>logo_path: <?php var_dump(theme_get_setting('logo_path', 'openaqua')); ?></pre>
<pre>C oa_logo_smart: <?php var_dump(theme_get_setting('oa_logo_smart', 'crescent')); ?></pre>
<pre>A oa_logo_smart: <?php var_dump(theme_get_setting('oa_logo_smart', 'openaqua')); ?></pre>
<pre>oa_logo_smart_path: <?php var_dump(theme_get_setting('oa_logo_smart_path', 'openaqua')); ?></pre>
<pre>dr: <?php print_r(drupal_realpath('public://0008cd07_090802145300.jpg')); ?></pre>
<pre>fcu: <?php print_r(file_create_url('public://0008cd07_090802145300.jpg')); ?></pre>
<pre>b: <?php print_r($base_url); ?></pre>

<pre>test3: <?php print_r(menu_load_links('gnc')); ?></pre>
<pre>test2: <?php var_dump($oa->alias2id('informations/pr')); ?></pre>
<pre>test: <?php print_r(node_type_load('service')); ?></pre>


#i18n_string_translation_update('taxonomy:term:1:name', 'Wee!', 'en');
$ths = list_themes();
$info = $ths['aquamonte']->info;
$hoge = explode('/', 'taxonomy/term/2');
$hoge[] = 'name';
$mage['langcode'] = 'en';
$live_types = node_type_get_types();		// An array of node types, as objects, keyed by the type.
$_types = array_keys($live_types);
$foo = (int) '-10';

$array_test = array(2,3,5);
$str = 'array';
$tester = ${$str . '_test'};

$alias = "administration/access";
$path = drupal_lookup_path("source", $alias);
$node = menu_get_object("node", 1, $path);


<pre>test2: <?php print_r(); ?></pre>


<pre>gbs: <?php print_r($glo->ini['blocks']); ?></pre>
<pre><?php var_dump($foo); ?></pre>
<p>tp: <?php echo path_to_theme(); ?></p>
<p>bn: <?php echo basename(__DIR__); ?></p>
<pre>t: <?php print_r(array_merge(array_values($oa->basis['themes']['fronts']), array_values($oa->basis['themes']['admins']))); ?></pre>
<code>p: <?php var_dump( $nav->path2id(drupal_lookup_path('source', 'general/about')) ); ?></code>


<pre>bas: <?php var_dump(explode(':', $oa->presets('oabas')['block_regions']['self']['keyvis'])); ?></pre>
<pre>t: <?php print_r($oa->basis['themes']['fronts']); ?></pre>
<pre>cs: <?php print_r(variable_get('oabas_css')); ?></pre>
<pre>infos: <?php print_r(system_get_info('theme')); ?></pre>
<pre>nml: <?php print_r($nav->ml_nodes); ?></pre>
<pre>n: <?php print_r($live_types); ?></pre>
<pre>t1: <?php print_r(taxonomy_term_load(1)); ?></pre>
<pre>pre: <?php print_r($oa->presets('oatax')); ?></pre>
<pre>gps: <?php print_r($glo->lang_challengers('en')); ?></pre>
<pre>tns: <?php print_r(translation_node_get_translations(1)); ?></pre>
<p>dir: <?php var_dump(is_dir(__DIR__ .'/test')); ?></p>
<p>test: <?php var_dump(is_dir('./test/')); ?></p>
<p>test_file: <?php var_dump(is_dir('test.php')); ?></p>

<pre>l: <?php print_r(i18n_menu_localize_tree(menu_tree('oatax-scenes'))); ?></pre>
<pre>321: <?php print_r(i18n_string_get_by_lid(321)); ?></pre>
<p><?php #var_dump(array_shift($hoge)); ?></p>
<pre><?php var_dump($hoge); ?></pre>
<pre>st: <?php print_r(i18n_string_translation_search('taxonomy:term:1:name', array('en', 'pt-br', 'ja'))); ?></pre>
<pre>sob: <?php print_r(i18n_string_get_string($hoge)); ?></pre>
<pre>19: <?php print_r(i18n_get_object('taxonomy_term', 1)); ?></pre>
<pre>18: <?php print_r(i18n_taxonomy_term_get_translation(taxonomy_term_load(1), 'en')); ?></pre>
<pre>18: <?php print_r(i18n_taxonomy_localize_terms(taxonomy_term_load(1))); ?></pre>
<p>dlp: <?php echo drupal_lookup_path('alias', 'node/1'); ?></p>
<pre>ll: <?php print_r(locale_language_list()); ?></pre>
<pre>fuga: <?php print_r(translation_path_get_translations('taxonomy/term/1')); ?></pre>
<pre>fuga: <?php print_r(translation_path_get_translations('node/5')); ?></pre>
<pre>f: <?php print_r($oa->iniobjts('oanav')); ?></pre>
<pre><?php print_r($info); ?></pre>
<pre>ins: <?php print_r(variable_get('theme_default'), 0); ?></pre>
<pre>bl: <?php print_r(block_list('sidebar_right')); ?></pre>
<pre>fnm: <?php print_r(menu_load_links('oanod-fnm')); ?></pre>
<pre>scn: <?php print_r(menu_load_links('oatax-scenes')); ?></pre>
<pre>fuga: <?php print_r(variable_get('node_options_news')); ?></pre>
<pre>hoge: <?php print_r(node_type_get_types()); ?></pre>
<pre>hoge: <?php print_r(_block_load_blocks()); ?></pre>

i18n_string_translate_list
<pre>gee: <?php print_r(taxonomy_get_term_by_name('妊娠・出産', 'scenes')); ?></pre>
<p>lang: <?php echo $language->language; ?></p>
<pre>ll: <?php print_r(language_list()); ?></pre>
<pre>def: <?php print_r($vls); ?></pre>
<pre>wii: <?php print_r(variable_get('menu_options_general')); ?></pre>
<pre>fuga: <?php print_r($fuga); ?></pre>


$hoge = array('hoge' => 2, 6, 'fii' => 150, 3);
$mage = array();

$vmn = 'scenes';
$_id = 'pregnancy';
$path = drupal_lookup_path('source', $vmn . '/' . $_id);
$tid = intval(substr($path, strrpos($path, '/') + 1));
$term = taxonomy_term_load($tid);
$fuga = taxonomy_term_load_multiple(array(), array('vid' => 1));
$vls = variable_get('language_default');
<p>test: <?php echo _g('test'); ?></p>
<pre>tv: <?php print_r(entity_load('taxonomy_vocabulary')); ?></pre>
<pre>tt: <?php print_r(entity_load('taxonomy_term')); ?></pre>
<p>path: <?php var_dump($path); ?></p>
<p>tidp: <?php echo "hoge:$tid"; ?></p>
<p>tid: <?php var_dump($tid); ?></p>
<pre>hoge: <?php print_r(language_negotiation_info()); ?></pre>
$sc = taxonomy_vocabulary_machine_name_load('scenes');
$tts = taxonomy_term_load_multiple(array(), array('vid' => $sc->vid));
$tt = taxonomy_term_load(12);
$pl = path_load('taxonomy/term/2');
$dp = drupal_lookup_path('alias', 'taxonomy/term/1');
$scs = _oa_get_ini($m_root . '/oatax', 'scenes');
$fscs = array_flip($scs);
$las = language_list();
$lat = language_types();
$pos = scandir(_openauto_dir() . '/translations');
$vls = variable_get('language_default');
$cou = variable_get('language_types');
$fii = variable_get('language_content_type_formality');
#$ntgt = node_type_get_types();
#$glo = _oaglo_get_pofiles();
#$po = parse_ini_file($oa_dir . '/translations/openauto.ja.po');
if (module_exists('Hoge')) {
	module_disable(array('Hoge'));
}

<pre>#1: <?php print_r(node_type_get_types()); ?></pre>
<pre>#2: <?php print_r($cou); ?></pre>
<pre>returns: <?php print_r(language_negotiation_info()); ?></pre>
<pre>returns: <?php print_r(_oa_props(__DIR__)); ?></pre>

<pre>returns: <?php print_r($las); ?></pre>
<pre>returns: <?php print_r(language_types()); ?></pre>

<pre>returns: <?php print_r($dp); ?></pre>
<pre>returns: <?php print_r($tts); ?></pre>
<pre><?php print_r($haa); ?></pre>
<pre><?php print_r($hii); ?></pre>
<p><?php phpinfo(INFO_ENVIRONMENT); ?></p>
<p><?php echo drupal_realpath(drupal_get_path('profile', 'openpublic')); ?></p>
<pre>Taxes: <?php print_r($taxes); ?></pre>
<pre>ini: <?php print_r($boo); ?></pre>
<p>base: <?php echo basename(__DIR__); ?></p>
<p>dir: <?php echo __DIR__; ?></p>
<p>file: <?php echo __FILE__; ?></p>

$infos = system_get_info('module', 'openauto');
$types = node_type_get_types();
$oa_dir = substr(__DIR__, 0, strrpos(__DIR__, '/'));
$fuga = _get_antis();
$hoges = _oa_get_ini(__DIR__, 'hoges');
$boo = parse_ini_file('/Users/hikarutamaki/Sites/htdocs/names/sandy_openauto/sites/all/modules/openauto/oa_sandra/oa_sandra.ini');
$taxes = taxonomy_vocabulary_load_multiple(false);
$add_nodes = menu_load_links('navigation');
$hee = shortcut_sets();
$foo = menu_load_links('shortcut-set-1');
$haa = menu_get_item('admin/modules#edit-modules-openauto');
$hii = menu_get_item();
$pas = drupal_get_form('pathauto_patterns_form');
*/
?>