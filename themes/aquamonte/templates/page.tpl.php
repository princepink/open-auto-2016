<?php

/**
 * @file
 * Default theme implementation to display a single Drupal page.
 *
 * The doctype, html, head and body tags are not in this template. Instead they
 * can be found in the html.tpl.php template in this directory.
 *
 * Available variables:
 *
 * General utility variables:
 * - $base_path: The base URL path of the Drupal installation. At the very
 *   least, this will always default to /.
 * - $directory: The directory the template is located in, e.g. modules/system
 *   or themes/bartik.
 * - $is_front: TRUE if the current page is the front page.
 * - $logged_in: TRUE if the user is registered and signed in.
 * - $is_admin: TRUE if the user has permission to access administration pages.
 *
 * Site identity:
 * - $front_page: The URL of the front page. Use this instead of $base_path,
 *   when linking to the front page. This includes the language domain or
 *   prefix.
 * - $logo: The path to the logo image, as defined in theme configuration.
 * - $site_name: The name of the site, empty when display has been disabled
 *   in theme settings.
 * - $site_slogan: The slogan of the site, empty when display has been disabled
 *   in theme settings.
 *
 * Navigation:
 * - $main_menu (array): An array containing the Main menu links for the
 *   site, if they have been configured.
 * - $secondary_menu (array): An array containing the Secondary menu links for
 *   the site, if they have been configured.
 * - $breadcrumb: The breadcrumb trail for the current page.
 *
 * Page content (in order of occurrence in the default page.tpl.php):
 * - $title_prefix (array): An array containing additional output populated by
 *   modules, intended to be displayed in front of the main title tag that
 *   appears in the template.
 * - $title: The page title, for use in the actual HTML content.
 * - $title_suffix (array): An array containing additional output populated by
 *   modules, intended to be displayed after the main title tag that appears in
 *   the template.
 * - $messages: HTML for status and error messages. Should be displayed
 *   prominently.
 * - $tabs (array): Tabs linking to any sub-pages beneath the current page
 *   (e.g., the view and edit tabs when displaying a node).
 * - $action_links (array): Actions local to the page, such as 'Add menu' on the
 *   menu administration interface.
 * - $feed_icons: A string of all feed icons for the current page.
 * - $node: The node object, if there is an automatically-loaded node
 *   associated with the page, and the node ID is the second argument
 *   in the page's path (e.g. node/12345 and node/12345/revisions, but not
 *   comment/reply/12345).
 *
 * Regions:
 * - $page['help']: Dynamic help text, mostly for admin pages.
 * - $page['highlighted']: Items for the highlighted content region.
 * - $page['content']: The main content of the current page.
 * - $page['sidebar_first']: Items for the first sidebar.
 * - $page['sidebar_second']: Items for the second sidebar.
 * - $page['header']: Items for the header region.
 * - $page['footer']: Items for the footer region.
 *
 * @see template_preprocess()
 * @see template_preprocess_page()
 * @see template_process()
 * @see html.tpl.php
 *
 * @ingroup themeable
 */
?>
<header id="crown">
<div class="liner formula">

<div class="zone" id="brand">
<?php if ($logo || $site_name || $site_slogan): ?>
<a href="<?php print $front_page; ?>" title="<?php print t('Home'); ?>" rel="home" id="backhome">
<?php if ($logo): ?>
<img src="<?php print $logo; ?>" width="<?php echo $am_logo_width; ?>" height="<?php echo $am_logo_height; ?>" alt="<?php print t('Logo'); ?>" />
<?php endif; ?>
<?php if ($site_name): ?>
<<?php echo $am_hh; ?> id="sitetitle">
<span id="site-name"><?php print $site_name; ?></span>
</<?php echo $am_hh; ?>>
<?php endif; ?>
<?php if ($site_slogan): ?>
<p id="site-slogan" class="gist"><?php print $site_slogan; ?></p>
<?php endif; ?>
</a>
<?php endif; ?>
</div><!--//#brand-->

<?php print render($page['header_1']); ?>
<?php print render($page['header_2']); ?>

</div><!--//.liner-->
</header>

<?php print render($page['expander']); ?>

<div id="tanker">
<div class="liner">

<div id="container" class="zone">
<?php print $messages; ?>

<main id="content"<?php echo $am_main_content_attributes; ?>>
<?php echo $am_page_header; ?>

<?php if ($tabs): ?>
<div class="tabs"><?php print render($tabs); ?></div>
<?php endif; ?>

<?php if ($action_links): ?>
<ul class="action-links"><?php print render($action_links); ?></ul>
<?php endif; ?>

<?php if ($is_front) { ?>
<?php print render($page['mighty']); ?>
<?php } ?>
<?php print render($page['content']); ?>

<?php echo $am_page_footer; ?>
</main><!--//#content-->
</div><!--//#container-->

<?php  #if ($page['sidebar']): ?>
<aside id="sider" class="zone">
<?php #$oax->lnb(current_path()); ?>
<?php print render($page['sidebar']); ?>
<?php if (!$is_front) { ?>
<?php print render($page['mighty']); ?>
<?php } ?>
</aside><!--//#sider-->
<?php #endif; ?>

</div><!--//.liner-->
</div><!--//#tanker-->

<footer id="booty">
<?php print render($page['footer_1']); ?>
<div class="liner">
<?php print render($page['footer_2']); ?>
</div><!--//.liner-->
</footer>
<?php #$oax->_dev(current_path()); ?>
<nav id="jumper" class="phantom"><a href="#crown" title="Back to this Page top"><span>back to page top</span></a></nav>
