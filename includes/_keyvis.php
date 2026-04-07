<?php
/**
 *	@file
 *	This file is not used in OpenAuto default.
 */

#global $theme_path, $base_path;
$oa = new OpenAuto();

$profile_path = drupal_get_path('profile', 'openauto');
$default = $profile_path . '/assets/keyvis.jpg';

$kv_path = $default;
$kv_info = image_get_info($kv_path);

$src = '/' . $kv_path;
$width = OaXpress::GRAND_WIDTH;
$height = round($width * $kv_info['height'] / $kv_info['width']);

?>
<div class="liner">
<img src="<?php echo $src; ?>" width="<?php echo $width; ?>" height="<?php echo $height; ?>" alt="<?php echo $oa->g('blocks:oavis:keyvis:title'); ?>" />
</div>

<?php 
/*


<pre>g: <?php print_r($oa->g('blocks:search:form:title')); ?></pre>
<pre>i: <?php print_r(i18n_string('blocks:search:form:title', 'サイト内検索')); ?></pre>

*/
?>